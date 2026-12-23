"""Bind embedded source notices to the runtime modules actually used by this build."""
import hashlib
import json
from pathlib import Path
import re

def module_fingerprints(path):
    data=Path(path).read_bytes()
    if len(data)<16 or data[0]!=0xf0:
        raise ValueError('Expected an OMF runtime library')
    page=int.from_bytes(data[1:3],'little')+3
    dictionary=int.from_bytes(data[3:7],'little')
    if page<16 or page&(page-1) or not page<=dictionary<=len(data):
        raise ValueError('Invalid OMF library bounds')
    result={}
    pos=page
    while pos<dictionary:
        if data[pos]==0xf1:
            break
        records=[]
        name=None
        while True:
            if pos+3>dictionary:
                raise ValueError('Truncated OMF record')
            kind=data[pos]
            length=int.from_bytes(data[pos+1:pos+3],'little')
            end=pos+3+length
            if length<1 or end>dictionary:
                raise ValueError('Invalid OMF record bounds')
            record=data[pos:end]
            payload=record[3:-1]
            if name is None:
                if kind!=0x80 or not payload or payload[0]+1>len(payload):
                    raise ValueError('Missing OMF module name')
                name=payload[1:1+payload[0]].decode('ascii')
            # Retain code, data, symbols, relocations and compiler options.
            # Only the module filename, file-dependency metadata and librarian
            # timestamp are excluded from the comparison with the source record.
            metadata=(kind==0x80 or (kind==0x88 and
                      (payload[:2]==b'\x80\xe9' or payload[:3]==b'\xc0\xfeT')))
            if not metadata:
                records.append(bytes([kind])+len(payload).to_bytes(4,'little')+payload)
            pos=end
            if kind in (0x8a,0x8b):
                break
        if name in result:
            raise ValueError('Ambiguous OMF module name: '+name)
        result[name]=hashlib.sha256(b''.join(records)).hexdigest()
        pos=(pos+page-1)//page*page
    return result

def verify_runtime(root,toolchain):
    reference=json.loads((root/'RUNTIME_MODULES.json').read_text(encoding='utf-8'))
    actual=module_fingerprints(toolchain/'lib386/nt/clib3r.lib')
    for name,item in reference['modules'].items():
        if actual.get(name)!=item['omf_semantic_sha256']:
            raise ValueError('Runtime module '+name+' differs from the verified source notice. '
                             'Review runtime provenance and embedded notices before using another runtime.')
    return reference

def verify_linked_modules(map_path,reference):
    linked=set(re.findall(r'clib3r\.lib\(([^)]+)\)',map_path.read_text()))
    expected=set(reference['modules'])
    if linked!=expected:
        raise ValueError('Linked runtime module inventory changed; update the source/license review: '+
                         repr(sorted(linked^expected)))
