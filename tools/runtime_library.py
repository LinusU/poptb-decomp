"""Read code contributions from the pinned MSVC 4.2 multithreaded CRT."""
import hashlib
from pathlib import PureWindowsPath

from tools.project import CONFIG, load_json


def members(path):
    data = path.read_bytes()
    expected = load_json(CONFIG / 'inputs.json')['msvc']['lib/LIBCMT.LIB']
    if hashlib.sha256(data).hexdigest() != expected:
        raise ValueError(f'{path}: wrong LIBCMT.LIB digest')
    # The pinned COFF archive uses long names indexed through the // member.
    offset = 8
    while offset < len(data):
        header = data[offset:offset+60]
        size = int(header[48:58])
        name = header[:16].strip()
        body = data[offset+60:offset+60+size]
        offset += 60 + size + size % 2
        if name == b'//':
            names = body
        elif name != b'/':
            start = int(name[1:])
            full = names[start:names.index(b'\0', start)].decode('ascii')
            yield PureWindowsPath(full).name, body
