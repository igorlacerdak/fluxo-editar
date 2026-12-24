"""Mede câmera, movimento e luz quadro a quadro. medir_movimento.py <video> <pasta de saida>
Câmera = movimento dominante (zoom %/s, pan % da largura/s, giro graus/s). Sobra = o que se mexe além da câmera."""
import sys, json, cv2, numpy as np
from pathlib import Path
cv2.setNumThreads(3); v=Path(sys.argv[1]); out=Path(sys.argv[2]); out.mkdir(parents=True,exist_ok=True)
c=cv2.VideoCapture(str(v)); fps=c.get(5); W=270; ant=hant=None; R=[]; cortes=[0]; i=0
while True:
    ok,q=c.read()
    if not ok: break
    H=int(q.shape[0]*W/q.shape[1]); q=cv2.resize(q,(W,H),interpolation=cv2.INTER_AREA); g=cv2.cvtColor(q,6); hsv=cv2.cvtColor(q,40); lab=cv2.cvtColor(q.astype(np.float32)/255,cv2.COLOR_BGR2Lab)
    h=cv2.calcHist([hsv],[0,1,2],None,[12,6,6],[0,180,0,256,0,256]); h=cv2.normalize(h,h).flatten(); L=lab[...,0]
    r=dict(q=i,L=float(L.mean()),L5=float(np.percentile(L,5)),L95=float(np.percentile(L,95)),b=float(lab[...,2].mean()),S=float(hsv[...,1].mean()/2.55))
    a4=cv2.resize(L,(3,4),interpolation=cv2.INTER_AREA); r['luzx']=float(a4[:,2].mean()-a4[:,0].mean()); r['luzy']=float(a4[0].mean()-a4[3].mean())
    if ant is not None:
        dif=float(np.abs(g.astype(int)-ant.astype(int)).mean()); co=float(cv2.compareHist(h,hant,cv2.HISTCMP_CORREL)); r['dif']=dif
        if (dif>22 and co<.75) or dif>45:
            if i-cortes[-1]>5: cortes.append(i)
            r['corte']=1
        else:
            y1=int(H*.72); m=np.full_like(ant,255); m[y1:int(H*.86)]=0   # fora a legenda
            p=cv2.goodFeaturesToTrack(ant,350,.006,5,mask=m)
            if p is not None and len(p)>12:
                n,st,_=cv2.calcOpticalFlowPyrLK(ant,g,p,None,winSize=(17,17),maxLevel=3); s=st.ravel()==1; a,b=p[s].reshape(-1,2),n[s].reshape(-1,2)
                M,inl=cv2.estimateAffinePartial2D(a,b,ransacReprojThreshold=.6) if len(a)>8 else (None,None)
                if M is not None:
                    e=np.hypot(M[0,0],M[1,0]); ce=np.array([W/2,H/2]); d=M[:,:2]@ce+M[:,2]-ce
                    r.update(zoom=float((e-1)*100*fps),pan=float(np.hypot(*d)/W*100*fps),px=float(d[0]/W*100*fps),py=float(d[1]/W*100*fps),giro=float(np.degrees(np.arctan2(M[1,0],M[0,0]))*fps),dentro=float(inl.mean()))
                    w=cv2.warpAffine(ant,M,(W,H),borderMode=cv2.BORDER_REPLICATE); r['sobra']=float((np.abs(g.astype(int)-w.astype(int))[:y1]>10).mean()*100)
    ant,hant=g,h; R.append(r); i+=1
cortes.append(i); P=[]
for a,b in zip(cortes,cortes[1:]):
    k=[x for x in R[a+1:b] if 'zoom' in x]
    if len(k)<4: P.append(dict(ini=round(a/fps,2),dur=round((b-a)/fps,2))); continue
    f=lambda n:np.array([x[n] for x in k]); z=f('zoom'); pn=f('pan'); vel=np.abs(z)*.5+pn
    P.append(dict(ini=round(a/fps,2),dur=round((b-a)/fps,2),zoom_total=round(float(z.sum()/fps),1),zoom_med=round(float(np.median(z)),1),px=round(float(f('px').sum()/fps),1),py=round(float(f('py').sum()/fps),1),giro=round(float(f('giro').sum()/fps),1),cam_parada=round(float((vel<.5).mean()*100)),vel_ini=round(float(vel[:8].mean()),1),vel_meio=round(float(vel[len(vel)//3:2*len(vel)//3+1].mean()),1),vel_fim=round(float(vel[-8:].mean()),1),sobra=round(float(np.median(f('sobra'))),1),L=round(float(np.mean([x['L'] for x in R[a:b]]))),contraste=round(float(np.mean([x['L95']-x['L5'] for x in R[a:b]]))),quente=round(float(np.mean([x['b'] for x in R[a:b]])))))
d=np.array([p['dur'] for p in P]); X=[x for x in R if 'zoom' in x]; vel=np.array([abs(x['zoom'])*.5+x['pan'] for x in X]); sob=np.array([x['sobra'] for x in X])
res=dict(video=v.name,fps=fps,quadros=i,planos=len(P),plano_mediano=float(np.median(d)),planos_dur=[float(x) for x in d],cam_parada_pct=round(float((vel<.5).mean()*100)),nada_mexe_pct=round(float(((vel<.5)&(sob<.15)).mean()*100)),sobra_mediana=round(float(np.median(sob)),1),P=P)
(out/f'{v.stem}_movimento.json').write_text(json.dumps(dict(resumo=res,quadros=R)),encoding='utf-8')
print(v.name,{k:res[k] for k in ('planos','plano_mediano','cam_parada_pct','nada_mexe_pct','sobra_mediana')}); 
for p in P: print(' '.join(f'{k}={v}' for k,v in p.items()))
