"""Omit only the verified zero BSS tail from a linked PE32 file.

No compression or executable stub. RVAs, virtual sizes, code, initialized data,
imports, resources and relocations remain unchanged. The loader supplies zeros.
Reject overlays, certificates, debug file pointers and unexpected layouts.
"""
import hashlib
import re
import struct

def sections(data):
    assert data[:2]==b'MZ'
    pe=struct.unpack_from('<I',data,60)[0]
    assert data[pe:pe+4]==b'PE\0\0' and struct.unpack_from('<H',data,pe+4)[0]==0x14c
    opt=pe+24
    assert struct.unpack_from('<H',data,opt)[0]==0x10b
    assert struct.unpack_from('<II',data,pe+12)==(0,0),'COFF symbols are not supported'
    headers=struct.unpack_from('<I',data,opt+60)[0]
    align=struct.unpack_from('<I',data,opt+36)[0]
    assert align>=512 and not align&(align-1)
    assert struct.unpack_from('<II',data,opt+96+4*8)==(0,0),'Signed image'
    assert struct.unpack_from('<II',data,opt+96+6*8)==(0,0),'Debug file pointers'
    table=opt+struct.unpack_from('<H',data,pe+20)[0]
    count=struct.unpack_from('<H',data,pe+6)[0]
    assert 1<=count<=16 and table+count*40<=headers<=len(data)
    result=[]
    for i in range(count):
        q=table+40*i
        name=data[q:q+8].split(b'\0')[0].decode('ascii')
        virtual,rva,raw,offset=struct.unpack_from('<IIII',data,q+8)
        assert raw and offset>=headers and offset+raw<=len(data)
        assert raw%align==offset%align==0
        assert struct.unpack_from('<IIHH',data,q+24)==(0,0,0,0)
        result.append(dict(name=name,virtual=virtual,rva=rva,raw=raw,offset=offset,
                           flags=struct.unpack_from('<I',data,q+36)[0],header=q))
    return pe,opt,headers,align,result

def section_image(data):
    _,opt,_,_,parts=sections(data)
    size=struct.unpack_from('<I',data,opt+56)[0]
    assert size<2*1024*1024
    image=bytearray(size);end=0
    for s in sorted(parts,key=lambda s:s['rva']):
        assert end<=s['rva'] and s['rva']+max(s['virtual'],s['raw'])<=size
        image[s['rva']:s['rva']+s['raw']]=data[s['offset']:s['offset']+s['raw']]
        end=s['rva']+max(s['virtual'],s['raw'])
    return bytes(image)

def omit_bss(data,map_text):
    pe,opt,headers,align,parts=sections(data)
    base=struct.unpack_from('<I',data,opt+28)[0]
    matches=re.findall(r'^_BSS\s+BSS\s+DGROUP\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s*$',map_text,re.M)
    assert len(matches)==1,'Expected one final BSS segment from the linker map'
    address,size=map(lambda x:int(x,16),matches[0])
    target=[s for s in parts if s['name']=='DGROUP']
    assert len(target)==1
    target=target[0];bss=address-base-target['rva']
    assert target['flags']&0x80000000 and not target['flags']&0x20000000
    assert size>0 and bss>=0 and bss+size==target['virtual']<=target['raw']
    assert not any(data[target['offset']+bss:target['offset']+target['raw']]),'BSS is not entirely zero'
    trimmed=(bss+align-1)//align*align
    assert trimmed<=target['raw']
    out=bytearray(data[:headers]);end=headers;changes=[]
    for s in sorted(parts,key=lambda s:s['offset']):
        assert s['offset']==end,'Unexpected gap or overlay'
        raw=trimmed if s is target else s['raw']
        new_offset=len(out)
        struct.pack_into('<II',out,s['header']+16,raw,new_offset)
        out.extend(data[s['offset']:s['offset']+raw])
        end=s['offset']+s['raw']
        changes.append({'name':s['name'],'rva':s['rva'],'virtual':s['virtual'],
                        'raw_before':s['raw'],'raw_after':raw,
                        'offset_before':s['offset'],'offset_after':new_offset})
    assert end==len(data),'Overlay is not supported'
    # Accounting fields only. SizeOfImage, addresses and permissions stay fixed.
    after_parts=sections(out)[4]
    struct.pack_into('<I',out,opt+8,sum(s['raw'] for s in after_parts if s['flags']&0x40))
    struct.pack_into('<I',out,opt+12,sum(max(0,s['virtual']-s['raw']) for s in after_parts if s['flags']&0x80000000))
    assert struct.unpack_from('<I',out,opt+64)[0]==0,'Nonzero PE checksum'
    original_image=section_image(data);new_image=section_image(out)
    assert original_image==new_image,'Loaded section image changed'
    return bytes(out),{'method':'Omit verified zero BSS file tail; no packer/stub',
        'bytes_before':len(data),'bytes_after':len(out),'saved_bytes':len(data)-len(out),
        'bss_bytes':size,'bss_rva':address-base,'loaded_section_image_identical':True,
        'loaded_section_image_sha256':hashlib.sha256(new_image).hexdigest(),'sections':changes}
