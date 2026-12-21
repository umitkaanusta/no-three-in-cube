"""Retry pairs left by special_split at a higher node cap. Usage: python3 a7/special_split_retry.py LEFT MOSTFRAC(0|1)"""
import sys; sys.path.insert(0,'.')
from multiprocessing import Pool
import a7.special_split as sp
from a7.special_cert import unpack, refute
def job(line):
    row=tuple(map(int,line.split())); U,F,G,Fp,Gp=unpack(row); out=[]
    for k,e in enumerate(sp.SIGS):
        n=[0]; r=refute(*sp.system(U,F,G,Fp,Gp,e),n,cap=60000,mostfrac=(sys.argv[2]=='1'))
        out.append((k,bool(r),n[0]))
        if not r: break
    return row,out
if __name__=='__main__':
    lines=[l for l in open(sys.argv[1]).read().split('\n') if l]
    with Pool(12) as p:
        left=0
        for row,out in p.imap_unordered(job,lines):
            ok=all(r for _,r,_ in out) and len(out)==len(sp.SIGS); left+=not ok
            print('OK' if ok else 'LEFT',row[:3],out,flush=True)
    print('left',left,'of',len(lines))
