"""Black box tests of the shipped v1 interface and lifetime rules."""
import ctypes as c,sys,json
from pathlib import Path
u=c.c_uint32
class Request(c.Structure):
    _fields_=[('handle',c.c_uint64),('op',u),('peer',u),('length',u),('capacity',u),('buffer',c.c_void_p)]
lib=c.CDLL(str(Path(sys.argv[1]).resolve()))
call=lib.krvn_v1
call.restype=c.c_int32
call.argtypes=[c.POINTER(Request)]
def check(x):
    if not x:raise ValueError('ABI contract failed')
check(call(None)==-2)
handles=[]
for _ in range(32):
    q=Request(0,1)
    check(call(q)==1 and q.handle not in handles)
    handles.append(q.handle)
check(call(Request(0,1))==-3)
for h in handles:
    check(call(Request(h,11,1,1,0,None))==-2)
    check(call(Request(h,11,1,1,1,None))==-2)
    check(call(Request(h,11,1,0,0,None))==-1)
    check(call(Request(h,100))==-2)
    for ticket in (b'',b'KRVN1.',b'KRVN2.bad',b'KRVN1.'+b'A'*1580,b'KRVN1.x\0y'):
        buf=c.create_string_buffer(ticket,2048)
        check(call(Request(h,5,0,len(ticket)+1,2048,c.addressof(buf)))==-2)
    for op in [15,15,18,18,2]:check(call(Request(h,op))==1)
    check(call(Request(h,7))==-2)
q=Request(0,1)
check(call(q)==1 and q.handle not in handles)
check(call(Request(q.handle,2))==1)
print(json.dumps(dict(id='P01',contexts=32,status='PASS')))
