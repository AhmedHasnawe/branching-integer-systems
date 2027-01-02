# Extract the main script (code object, marshal format) from NO_MM_Nuclei_Scanner_EN.exe (PyInstaller bundle, Python 3.14).
# usage: pip install pyinstaller ; python3 extract_from_exe.py NO_MM_Nuclei_Scanner_EN.exe no_mm_effective_nuclei_gui_en.marshal
# The .marshal file is loaded and run unchanged by load.py (needs CPython 3.14, same bytecode version).
import sys
from PyInstaller.archive.readers import CArchiveReader
arc = CArchiveReader(sys.argv[1])
name = 'no_mm_effective_nuclei_gui_en'
data = arc.extract(name)            # 's' entry = marshalled code object of the main script
open(sys.argv[2], 'wb').write(data)
print(name, len(data), 'bytes')
