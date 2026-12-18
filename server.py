# Optional alternative launcher (needs Python):  python server.py
import http.server, subprocess, os, sys, re
D=os.path.dirname(os.path.abspath(__file__)); os.chdir(D)
EXE=os.path.join(D,'cyber_chowki.exe' if os.name=='nt' else 'cyber_chowki')
class H(http.server.BaseHTTPRequestHandler):
    def send(s,t,ct='text/plain; charset=utf-8',code=200):
        b=t.encode(); s.send_response(code); s.send_header('Content-Type',ct); s.send_header('Content-Length',str(len(b))); s.end_headers(); s.wfile.write(b)
    def do_GET(s):
        if s.path=='/api/file': s.send(open('pcs.txt').read() if os.path.exists('pcs.txt') else '')
        elif s.path in('/','/index.html'): s.send(open('index.html',encoding='utf8').read(),'text/html; charset=utf-8')
        else: s.send('not found',code=404)
    def do_POST(s):
        body=s.rfile.read(int(s.headers.get('Content-Length',0))).decode()
        if s.path=='/api/run':
            if not re.fullmatch(r'[0-9\r\n]{1,4000}',body): return s.send('ERR bad input',code=400)
            open('input.txt','w').write(body)
            r=subprocess.run([EXE],cwd=D,stdin=open('input.txt'),capture_output=True)
            s.send(r.stdout.decode('latin-1'))
        elif s.path=='/api/write':
            ok=True
            for ln in body.split('\n'):
                w=ln.split()
                if not w: continue
                if len(w)<4 or not w[0].isdigit() or not all(x.isdigit() for x in w[3:]) or len(w)!=4+int(w[3]): ok=False
            if ok: open('pcs.txt','w').write(body); s.send('OK')
            else: s.send('ERR that is not the pcs.txt format',code=400)
        else: s.send('not found',code=404)
    def log_message(*a): pass
p=int(sys.argv[1]) if len(sys.argv)>1 else 8080
print('Running at http://localhost:%d/'%p); http.server.HTTPServer(('localhost',p),H).serve_forever()
