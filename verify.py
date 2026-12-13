"""Verify the six weighted graphs and the growth certificate. No float spectral tests."""
import math

import numpy as np
import scipy.sparse as sp

MULT = {3:2, 5:2, 9:2, 17:1, 6:2, 10:1}
PREFIX = [4,44,350,3004,24706,193406,1346758,8650416,52128242,299349210,
          1653637492,8828301226,45743165894,230934909328,1139486126866,5510071794736]
SCALE=10**25
LOW=35438756462827196195564921
HIGH=LOW+1

def read(p):
    with open(f'p{p}.txt') as f:
        n,s=map(int,next(f).split())
        a=np.full(n,-1,dtype=np.int64)
        I,J=[],[]
        for line in f:
            i,v,*js=map(int,line.split())
            assert 1<=i<=n and a[i-1]==-1 and v in (0,1) and len(js)<=11
            a[i-1]=v
            I.extend([i-1]*len(js))
            J.extend(js)
    assert min(a)>=0
    A=sp.csr_matrix((np.ones(len(I),dtype=np.int64),(I,np.array(J)-1)),shape=(n,n))
    return A,s-1,a

def rows(A):
    return [np.repeat(A.indices[i:j],A.data[i:j]).tolist()
            for i,j in zip(A.indptr,A.indptr[1:])]

def mul(R,x):
    return [sum(x[i] for i in r) for r in R]

def perron_check(D,p):
    R=rows(D)
    x=[1]*len(R)
    for _ in range(160):
        x=mul(R,x)
    y=mul(R,x)
    assert min(x)>0
    approx=y[0]/x[0]
    if p==10:
        assert all(LOW*a<SCALE*b<HIGH*a for a,b in zip(x,y))
        coeff=list(map(int,open('root.txt').read().split()))
        assert len(coeff)==381 and coeff[0]==1
        # Horner on ones. Six extra steps remove the transient at eigenvalue 0.
        x=[1]*len(R)
        for c in coeff[1:]+[0]*6:
            x=[t+c for t in mul(R,x)]
        assert not any(x)
        # Interval Horner for derivative and signs for the two endpoints.
        def signval(c,t):
            v=c[0];d=1
            for b in c[1:]:
                d*=SCALE
                v=v*t+b*d
            return (v>0)-(v<0)
        assert signval(coeff,LOW)*signval(coeff,HIGH)==-1
        lo=hi=380;d=1
        for j in range(1,380):
            d*=SCALE
            b=coeff[j]*(380-j)*d
            lo,hi=min(lo*LOW,lo*HIGH)+b,max(hi*LOW,hi*HIGH)+b
        assert lo>0 or hi<0
    else:
        assert all(1000*b<3401*a for a,b in zip(x,y))
    return approx

def quotient(C):
    # Stable partition by internal transition counts across all recurrent blocks.
    u,v=C.nonzero()
    x=np.repeat(u,C.data); y=np.repeat(v,C.data)
    count=np.bincount(x); offset=np.cumsum(count)-count
    col=np.ones(C.shape[0],dtype=np.int32)
    while True:
        keys=np.zeros((len(col),12),dtype=np.int32)
        keys[:,0]=col
        keys[x,1+np.arange(len(x))-offset[x]]=col[y]
        keys[:,1:].sort(axis=1)
        _,idx,new=np.unique(keys,return_index=True,return_inverse=True,axis=0)
        new=new.ravel()+1
        if new.max()==col.max():break
        col=new
    P=sp.csr_matrix((np.ones(len(new),dtype=np.int64),(np.arange(len(new)),new-1)),
                    shape=(len(new),len(idx)))
    D=C[idx,:]@P
    assert (C@P!=P@D).nnz==0
    return D,new

def leading_constant(A,s,v,k,L,u,start,size,order,rho):
    # Numerical check only. Carry the highest Laurent coefficient of each block.
    val=np.zeros(A.shape[0]); inv=1.0/rho
    for i in range(k):
        S=u[start[i]:start[i]+size[i]]
        if size[i]==1:
            j=S[0];a,b=A.indptr[j:j+2]
            dest=A.indices[a:b]
            yes=order[L[dest]]==order[i]
            val[j]=(v[j] if order[i]==0 else 0.)+inv*(A.data[a:b][yes]@val[dest[yes]])
        else:
            B=A[S,:][:,S].astype(float)
            r=l=np.ones(len(S))
            for _ in range(160):
                r=(B@r)*inv
                l=(B.T@l)*inv
            f=A[S,:]@(val*(order[L]==order[i]-1))*inv
            if order[i]==1:f+=v[S]
            val[S]=r*((l@f)/(l@r))
    return val[s]/math.factorial(6)

def study(p):
    A,s,v=read(p)
    n=A.shape[0]
    assert len(sp.csgraph.breadth_first_order(A,s,return_predecessors=False))==n
    k,L=sp.csgraph.connected_components(A,connection='strong')
    size=np.bincount(L);u=np.argsort(L);start=np.cumsum(size)-size
    I,J=A.nonzero()
    assert np.all(L[I]>=L[J]) # SciPy returns reverse topological order here
    live=L[I]!=L[J]
    R=sp.csr_matrix((np.ones(sum(live),dtype=np.int64),(L[I[live]],L[J[live]])),shape=(k,k))
    cyclic=size>1
    assert np.all(cyclic==(np.bincount(L,weights=A.diagonal(),minlength=k)>0))
    order=np.full(k,-10**7,dtype=int)
    order[L[v==1]]=0
    for i in range(k):
        T=R.indices[R.indptr[i]:R.indptr[i+1]]
        if len(T):order[i]=max(order[i],order[T].max())
        order[i]+=int(cyclic[i])
    assert min(order)>=0 and order[L[s]]==7
    B=sp.csr_matrix((A.data[~live],(I[~live],J[~live])),shape=A.shape)
    m=np.flatnonzero(cyclic[L]);C=B[m,:][:,m]
    D,labels=quotient(C)
    for i in np.flatnonzero(cyclic):
        assert len(np.unique(labels[L[m]==i]))==D.shape[0]
    rho=perron_check(D,p)
    print(p,n,cyclic.sum(),D.shape[0],order[L[s]],'%.15f'%rho,flush=True)
    if p==10:
        print('C (numerical)',leading_constant(A,s,v,k,L,u,start,size,order,rho),flush=True)
    out=[]
    # 8 base-10^8 limbs, with at most eleven summands per entry.
    x=np.zeros((n,8),dtype=np.int64);x[:,0]=v
    for i in range(101):
        out.append(sum(int(t)*10**(8*j) for j,t in enumerate(x[s])))
        x=A@x
        for j in range(7):
            x[:,j+1]+=x[:,j]//10**8
            x[:,j]%=10**8
        assert x[:,7].max()<10**8
    return out

if __name__=='__main__':
    total=[0]*101
    for p,w in MULT.items():
        total=[a+w*b for a,b in zip(total,study(p))]
    assert total[:24]==[0]*8+PREFIX
    print('prefix OK',total[24:27])
    with open('terms.txt','w') as f:
        for n,value in enumerate(total):print(n,value,file=f)
