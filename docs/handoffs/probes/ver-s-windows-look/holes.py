import json,os,subprocess,sys
S='/tmp/claude-0/s/333497898995/scratchpad'; L=S+'/jd/scripts/windows-look.py'
base={'h.h':'#pragma once\ninline int twice(int x) { return 2 * x; }\n','plain.cpp':'#include "h.h"\nint plain() { return twice(2); }\n','app/a.h':'#pragma once\ninline int a() { return 1; }\n','app/a.cpp':'#include "a.h"\n#include "../h.h"\nint q() { return a(); }\n','tab.cpp':'int table[] = {\n#include "t.inc"\n};\n','t.inc':'1, 2\n'}
cases={'all, app/a.cpp not in the build tree':({},['--all']),
'a header whose only includer is not in the build tree':({'app/a.h':'#pragma once\nstatic int gone() { return 1; }\ninline int a() { return 1; }\n'},['HEAD']),
'a header with one includer in the tree and one out':({'h.h':'#pragma once\ninline int twice(int x) { return 2 * x; } // new\n'},['HEAD']),
'a changed .inc that breaks its includer':({'t.inc':'1, 2, foo\n'},['HEAD']),
'a source that says Linux only, with a fault too':({'plain.cpp':'#if defined(_WIN32)\n#error "Linux only: x"\n#endif\nint z() { return nosuch; }\n'},['HEAD']),
'a new .c and .mm':({'new.c':'int c(void) { return 1; }\n','w.mm':'int m;\n'},['HEAD'])}
def w(d,f,t):
    p=os.path.join(d,f); os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w').write(t)
for n,(name,(ch,args)) in enumerate(cases.items()):
    d=f'{S}/jr/wlk/{os.getpid()}-{n}'; os.makedirs(d); g=lambda *a: subprocess.run(['git','-c','user.name=t','-c','user.email=t@t.invalid',*a],cwd=d,check=True,capture_output=True)
    g('init','-q','.')
    for f,t in base.items(): w(d,f,t)
    w(d,'build/compile_commands.json',json.dumps([{'directory':d+'/build','command':f'c++ -std=c++20 -c {d}/{f}','file':f'{d}/{f}'} for f in ('plain.cpp','tab.cpp')])); w(d,'.gitignore','build\n')
    g('add','-A'); g('commit','-qm','b')
    for f,t in ch.items(): w(d,f,t)
    g('add','-A')
    r=subprocess.run([sys.executable,L,'--build','build',*args],cwd=d,capture_output=True,text=True)
    print('---',name,'\n   exit',r.returncode,'|',' / '.join(l for l in r.stdout.strip().split('\n') if 'not seen by' not in l))
