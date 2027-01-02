import marshal,types,sys
def load():
    c=marshal.loads(open(__import__('os').environ.get('NUCLEI_MARSHAL','no_mm_effective_nuclei_gui_en.marshal'),'rb').read())
    m=types.ModuleType('nuc'); sys.modules['nuc']=m; exec(c,m.__dict__); return m
