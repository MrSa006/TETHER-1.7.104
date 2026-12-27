"""Read-only static validation for the two TETHER hooks (no game files included)."""
import argparse
import hashlib
import pathlib
import struct

EXPECTED_EXE = '846efccf0c1374d71f892907f46549560f2fcb0a75cb87a3eed438baa0f1402f'
EXPECTED_DB = '8aab3dd251d135b849bd983f86a4a205c920fa3e81f8e30c0e63ccfef9423842'

def verify(exe_path, lib_path):
    exe = pathlib.Path(exe_path).read_bytes()
    lib = pathlib.Path(lib_path).read_bytes()
    if hashlib.sha256(exe).hexdigest() != EXPECTED_EXE or hashlib.sha256(lib).hexdigest() != EXPECTED_DB:
        raise ValueError('Reference SHA-256 mismatch. Revalidate before building for a different executable or database.')
    fmt, major, minor, patch, build, name, ptr_size, count = struct.unpack_from('<5I64sQQ', lib)
    if (fmt, major, minor, patch, build, ptr_size) != (5, 1, 7, 104, 0, 8) or len(lib) != 100 + 4 * (count - 1):
        raise ValueError('Unsupported Address Library header')
    def offset(id):
        if not 1 <= id < count:
            raise ValueError(f'Address Library ID out of range: {id}')
        return struct.unpack_from('<I', lib, 100 + (id - 1) * 4)[0]
    pe = struct.unpack_from('<I', exe, 0x3c)[0]
    if exe[pe:pe+4] != b'PE\0\0' or struct.unpack_from('<H',exe,pe+24)[0] != 0x20b:
        raise ValueError('Expected PE32+ executable')
    num_sections = struct.unpack_from('<H',exe,pe+6)[0]
    opt_size = struct.unpack_from('<H',exe,pe+20)[0]
    image_base = struct.unpack_from('<Q',exe,pe+24+24)[0]
    sections = []
    for i in range(num_sections):
        _, _, rva, raw_size, raw_position = struct.unpack_from('<8sIIII', exe, pe+24+opt_size+i*40)
        sections.append((rva, raw_size, raw_position))
    def read(rva,size):
        for start, length, file_pos in sections:
            if start <= rva and rva+size <= start+length:
                p=file_pos+rva-start
                return exe[p:p+size]
        raise ValueError(f'RVA {rva:#x} not backed by file bytes')
    site=offset(37943)+0x51
    b=read(site,5)
    if b[0] != 0xe8 or site+5+struct.unpack_from('<i',b,1)[0] != offset(19664):
        raise ValueError('SpeedHook CALL mismatch')
    vtable=offset(208040)
    ptr=struct.unpack('<Q',read(vtable+0xad*8,8))[0]
    if ptr-image_base != offset(40447):
        raise ValueError('PlayerUpdateHook slot mismatch')
    print(f'PASS SpeedHook: 37943+0x51 -> 19664 (RVA {site:#x} -> {offset(19664):#x})')
    print(f'PASS PlayerUpdateHook: 208040[0xAD] -> 40447 (RVA {vtable:#x} -> {offset(40447):#x})')
    print('Static verification only; this does not prove runtime compatibility of dependencies.')

if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exe')
    parser.add_argument('address_library')
    args=parser.parse_args()
    verify(args.exe,args.address_library)
