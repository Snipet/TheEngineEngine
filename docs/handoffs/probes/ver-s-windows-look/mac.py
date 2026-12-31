import json,os,subprocess,sys
S='/tmp/claude-0/s/333497898995/scratchpad'; L=S+'/jd/scripts/windows-look.py'
C={'a function only the Linux branch uses (the twin of bootId)':'namespace { int boot() { return 7; } }\nint plain()\n{\n#if defined(__linux__)\n    return boot();\n#else\n    return 0;\n#endif\n}\n',
'a fault in the Apple branch':'int plain()\n{\n#if defined(__APPLE__)\n    return nosuch;\n#else\n    return 0;\n#endif\n}\n',
'a header the Mac has not, unguarded: sys/prctl.h':'#include <sys/prctl.h>\nint plain() { return ::prctl(PR_GET_DUMPABLE); }\n',
'sys/epoll.h':'#include <sys/epoll.h>\nint plain() { return ::epoll_create1(0); }\n',
'x86 intrinsics on an arm64 Mac':'#include <immintrin.h>\nint plain() { return _mm_cvtsi128_si32(_mm_set1_epi32(3)); }\n',
'pthread_setname_np with two arguments':'#include <pthread.h>\nint plain() { return ::pthread_setname_np(::pthread_self(), "x"); }\n'}
for n,(name,t) in enumerate(C.items()):
    d=f'{S}/jr/wlk/m{os.getpid()}-{n}'; os.makedirs(d+'/build'); g=lambda *a: subprocess.run(['git','-c','user.name=t','-c','user.email=t@t.invalid',*a],cwd=d,check=True,capture_output=True)
    g('init','-q','.'); open(d+'/plain.cpp','w').write('int plain() { return 1; }\n'); open(d+'/.gitignore','w').write('build\n')
    json.dump([{'directory':d+'/build','command':f'c++ -std=c++20 -c {d}/plain.cpp','file':d+'/plain.cpp'}],open(d+'/build/compile_commands.json','w')); g('add','-A'); g('commit','-qm','b'); open(d+'/plain.cpp','w').write(t)
    r=subprocess.run([sys.executable,L,'--libcxx','--build','build','HEAD'],cwd=d,capture_output=True,text=True); print('exit',r.returncode,'|',name)
