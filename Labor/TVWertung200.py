from pathlib import Path
w=Path.cwd()
wm=[list(map(int,s.split())) for s in (w/'TV200.tsv').read_text().splitlines() if s.split()[2]=='4']
assert len(wm)==181
groups=[0]*10;wins=[0]*10;competitors=set()
for i,q in enumerate(wm):
 assert q[3]==i and q[5]==0
 va,vb=q[11:13];result=q[10];competitors.update([va,vb])
 assert va!=vb
 if i<150:
  groups[va%10]+=3 if result==0 else int(result<0)
  groups[vb%10]+=3 if result==1 else int(result<0)
 else:
  if result<0:result=0 if q[13]>q[14] or (q[13]==q[14] and va<vb) else 1
  victor=[va,vb][result];wins[victor%10]+=1
assert len(competitors)==100
order=sorted(range(10),key=lambda j:(-(groups[j]+3*wins[j]),-wins[j],j))
assert list(map(int,(w/'TV200-Pokal.txt').read_text().split()))==[victor,order[0]]
table=[list(map(int,s.split()[1:])) for s in (w/'Sendungen.tsv').read_text().splitlines() if s.startswith('TEAM')]
assert table==[[i+1,groups[i],wins[i],groups[i]+3*wins[i]] for i in order]
print('OK',victor,order[0]+1,table[0],sum(wins),len(competitors))
# Verify the schedule separately from the simulated matches.
import itertools
plan=(w/'Sendungen.tsv').read_text(encoding="utf-8").splitlines()
assert [int(line.split("\t")[0]) for line in plan[:699]]==list(range(699))
assert plan[699].split()[:5]==["END","699","699","0","0"]
assert all(s.split("\t")[3]=="0" for s in plan[:699])
assert all(int(s.split("\t")[-1])==k or (k==7 and "Karriere" in s) for k,s in enumerate(plan[:100]))
assert len(set(s.split("\t")[-2] for s in plan[:699]))==100
for n,(left,right) in enumerate(itertools.combinations(range(100),2)):
 rank=left*(199-left)//2+right-left-1
 assert rank==n
assert n==4949
assert len({(i%100,(i//100+i%100)%100) for i in range(10000)})==10000
print("699 programmes, 4950 pair indices x 10000 requested mode/arena tuples. Not a 49.5M match run.")
