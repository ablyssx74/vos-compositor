# usage: qctl.py NAME shot HEAD FILE | sh 'cmd' [secs] | key a,b | click
import socket, json, sys, time
N=sys.argv[1]; D='/home/vtest/vmtest/'+N; m=sys.argv[2]
def qmp(c, **a):
    q=socket.socket(socket.AF_UNIX); q.connect(D+'/qmp'); f=q.makefile('rw'); f.readline()
    for cmd,args in (('qmp_capabilities',{}),(c,a)):
        f.write(json.dumps({'execute':cmd,'arguments':args})+'\n'); f.flush()
        while True:
            r=json.loads(f.readline())
            if 'return' in r or 'error' in r: break
    return r
if m=='shot': print(qmp('screendump',filename=D+'/'+sys.argv[4],format='png',device='vga0',head=int(sys.argv[3])))
elif m=='key':
    for k in sys.argv[3].split(','): qmp('send-key',keys=[{'type':'qcode','data':k}]); time.sleep(.3)
elif m=='click':
    x=int(sys.argv[3]); y=int(sys.argv[4])
    ev=lambda *e: qmp('input-send-event',events=list(e))
    ax=lambda a,v: {'type':'abs','data':{'axis':a,'value':v}}
    ev(ax('x',x*32767//2303),ax('y',y*32767//799)); time.sleep(.4)
    ev({'type':'btn','data':{'button':'left','down':True}}); time.sleep(.15)
    ev({'type':'btn','data':{'button':'left','down':False}})
elif m=='drag':
    x1,y1,x2,y2=[int(a) for a in sys.argv[3:7]]
    ev=lambda *e: qmp('input-send-event',events=list(e))
    ax=lambda a,v: {'type':'abs','data':{'axis':a,'value':v}}
    pos=lambda x,y: ev(ax('x',x*32767//2303),ax('y',y*32767//799))
    pos(x1,y1); time.sleep(.4)
    ev({'type':'btn','data':{'button':'left','down':True}}); time.sleep(.3)
    for i in range(1,11): pos(x1+(x2-x1)*i//10,y1+(y2-y1)*i//10); time.sleep(.1)
    time.sleep(.3); ev({'type':'btn','data':{'button':'left','down':False}})
elif m=='sh':
    s=socket.socket(socket.AF_UNIX); s.connect(D+'/shell'); s.settimeout(2)
    s.sendall(('\n'+sys.argv[3]+'; echo ==DO""NE==\n').encode())
    out=b''; end=time.time()+(float(sys.argv[4]) if len(sys.argv)>4 else 20)
    while time.time()<end:
        try:
            out+=s.recv(4096)
            if b'==DONE==\r\n' in out.replace(b'==DO""NE==\r\n',b''): break
        except (TimeoutError, socket.timeout): pass
    import re
    txt=re.sub(r'\x1b\[[?0-9;]*[a-zA-Z]','',out.decode(errors='replace')).replace('\r','')
    print(txt)
