# usage: P=/path/to/python3.14 bash cmp.sh a b L [timeout]   (needs ./hyb built from hybrid_explorer/hyb.c, and load.py + the .marshal here)
a=$1; b=$2; L=$3
r=$(timeout ${4:-600} $P -I bench.py $a $b $L 2>/dev/null | tail -1)
t0=$(date +%s.%N); ./hyb $a $b $b 1 $L > /tmp/h.txt 2>/tmp/h.err; t1=$(date +%s.%N)
hs=$(awk '{print $6+0}' /dev/null; python3 - "$r" <<'P'
import sys,json
r=sys.argv[1]
H=set()
for l in open('/tmp/h.txt'):
    p=l.split(); a,b,t,k=int(p[1]),int(p[2]),int(p[4]),int(p[5]); q=list(map(int,p[6:]))
    # recover minimum: solve x from word
    from fractions import Fraction
    x=Fraction(0); 
    # x = b*C/D with C=sum a^{t-1-j}2^{S_j}
    C=0;S=0
    for j,qq in enumerate(q): C+=a**(t-1-j)*2**S; S+=qq
    D=2**k-a**t; H.add((b*C//D,t,k))
if not r: print("NUC: timeout/fail"); print("HYB",sorted(H)); sys.exit()
R=json.loads(r); N={tuple(x) for x in R['births']}
print(f"NUC {R['time']:.3f}s cycles={len(N)}  HYB cycles={len(H)} same={N==H}")
if N!=H: print(" only NUC",sorted(N-H)[:10]," only HYB",sorted(H-N)[:10])
P
)
echo "$a n+$b L=$L | $hs | HYB $(echo "$t1-$t0"|bc)s"
