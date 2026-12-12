// Afterglow — original 60-second instrumental. Render with ./render.sh.
// All percussion, oscillators, textures and effects are synthesized here.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <random>
#include <vector>
using namespace std;

constexpr int sr=48000, frames=60*sr;
constexpr double pi=3.141592653589793, beat=60./119., bar=4*beat;
struct Stereo {
    float l=0, r=0;
    Stereo operator+(Stereo b)const{return {l+b.l,r+b.r};}
    Stereo operator*(double g)const{return {float(l*g),float(r*g)};}
    Stereo flip()const{return {r,l};}
};
using Track=vector<Stereo>;
Track pad(frames), bass(frames), arp(frames), theme(frames), kick(frames),
      snare(frames), hats(frames), echoBus(frames), send(frames), mix(frames);
mt19937 gen(119);
double noise(){return double(gen())/2147483648.-1.;}
double hz(double midi){return 440*exp2((midi-69)/12);}
double sine(double cycles){return sin(2*pi*cycles);}
double ease(double x){x=clamp(x,0.,1.); return x*x*(3-2*x);}
Stereo pan(double p){return {float(sqrt(1-p)),float(sqrt(1+p))};}
struct LP {
    double y=0;
    double run(double x,double freq){y+=(1-exp(-2*pi*freq/sr))*(x-y); return y;}
};
// Harmonic tables, from a dark triangle-like fundamental to a bright ramp.
constexpr int tableSize=4096;
double waves[5][tableSize+1];
void makeTables(){
    for(int k=0;k<5;k++) for(int j=0;j<=tableSize;j++)
        for(int h=1;h<=(1<<k);h++)
            waves[k][j]+=sine(double(j)*h/tableSize)*exp(-.85*(h-1)/(1<<k))/h;
}
double wave(double p,int k){
    double pos=(p-floor(p))*tableSize;
    int i=int(pos);
    return waves[k][i]+(waves[k][i+1]-waves[k][i])*(pos-i);
}
template<class F> void play(Track& dst,double start,double length,F sample){
    int n=round(start*sr), count=round(length*sr);
    for(int j=0;j<count && n+j<frames;j++){
        Stereo x=sample(double(j)/sr);
        if(n+j>=0)dst[n+j]=dst[n+j]+x;
    }
}
// Bass MIDI note, close-voiced pad, and a separate repeating bell pattern.
struct Chord {int low; array<int,5> keys; array<int,4> top;};
const Chord A {33,{57,61,64,68,71},{76,81,83,85}},
            E {32,{56,59,64,66,71},{76,80,83,78}},
            Fs{30,{57,61,64,68,73},{73,76,80,81}},
            D {38,{57,61,64,66,69},{73,76,78,81}},
            endA{33,{57,61,64,69,71},{76,81,83,85}};
const Chord progression[]={A,D, A,E,Fs,D, A,E,Fs,D, A,E,Fs,D, endA};

void strings(const Chord& c,int b){
    double duration=b==28?3.2:2*bar;
    for(int v=0;v<5;v++)for(int side=-1;side<=1;side++){
        double ph=noise(), drift=noise(), f=hz(c.keys[v]+side*.065+.009*noise());
        Stereo space=pan(.81*side+.105*(v%3-1))*(side==0?.017:.014);
        LP low;
        play(pad,b*bar+.009*v,duration+.85,[&](double t){
            ph+=f/sr*(1+.0014*sine(t*.27+drift)+.0006*sine(t*4.1+drift));
            double env=ease(t/.31)*ease((duration+.85-t)/1.05);
            double cut=1000+460*sine(.092*t+drift)+320*ease((b-2)/6.);
            return space*(env*low.run(wave(ph,4),cut));
        });
    }
}
void pulse(double start,int note,double strength){
    double f=hz(note), ph=0;
    LP filter1,filter2;
    play(bass,start,.25*beat+.025,[&](double t){
        ph+=f/sr*(1+.017*exp(-t*120));
        double cutoff=245+strength*1050*exp(-t*31);
        double x=.64*wave(ph,4)+.26*wave(ph*2,4)+.32*sine(ph);
        x=filter2.run(filter1.run(x,cutoff),cutoff*1.7);
        double env=ease(t/.004)*(.71+.29*exp(-t*20))*ease((.25*beat+.025-t)/.049);
        return pan(0)*(.177*strength*env*tanh(1.4*x));
    });
}
void bell(double start,int pitch,double gain,double position){
    double ph=0, f=hz(pitch);
    play(arp,start,1.2,[&](double t){
        ph+=f/sr;
        double x=.68*sine(ph+.69*exp(-13*t)*sine(2.002*ph))
                +.27*wave(ph*1.002,2)+.1*exp(-8*t)*sine(ph*3.993);
        return pan(position)*(x*gain*ease(t/.009)*exp(-6.7*t)*ease((1.2-t)/.15));
    });
}
// The melody leaves space for a dotted-eighth echo.
void line(double beatAt,int key,double beats,double level,int slide=0){
    double p=0,f=hz(key), dur=beats*beat;
    LP roundOff;
    play(theme,beatAt*beat,dur+.44,[&](double t){
        double cents=5*sine(4.55*t)*ease(t/.42)-slide*100*exp(-t*28);
        p+=f*exp2(cents/1200)/sr;
        double env=ease(t/.045)*(.68+.32*exp(-6*t))*ease((dur+.44-t)/.52);
        double y=.52*wave(p,3)+.28*wave(p*1.004,2)+.26*sine(p*.5);
        return pan(.09*sine(t*.66))*(env*level*roundOff.run(y,1280+1050*exp(-t*9)));
    });
}
void drum(double at,double strength){
    LP top;
    play(kick,at,.41,[&](double t){
        double ph=49*t+2.15*(1-exp(-t*66))+.53*(1-exp(-t*480));
        double body=tanh(1.65*sine(ph))*exp(-t*10.8);
        double click=top.run(noise(),3400)*exp(-t*340);
        return pan(0)*(.44*strength*(body+.49*click)*ease(t/.001)*ease((.41-t)/.1));
    });
}
void backbeat(double at,double strength){
    LP low,mid,air,box;
    play(snare,at,.34,[&](double t){
        double ph=183*t+.96*(1-exp(-t*72));
        double skin=(sine(ph)+.45*sine(ph*1.664))*exp(-t*22);
        double n=noise(), hiss=air.run(n,7900)-low.run(n,1450);
        double clay=mid.run(n,2600)-box.run(n,490);
        double flams=exp(-t*30)+.43*exp(-fmod(t,.011)*260)*exp(-t*18);
        double x=.62*skin+1.8*clay*flams+1.52*hiss*exp(-t*13);
        return pan(.035)*(.255*strength*x*ease(t/.0013)*ease((.34-t)/.14));
    });
}
void tick(double at,double vol,bool open,double pos){
    LP lo,hi;
    play(hats,at,.26,[&](double t){
        double n=noise()+.14*(sine(t*6031)+sine(t*7373)+sine(t*4807));
        double s=hi.run(n,10800)-lo.run(n,4600);
        return pan(pos)*(vol*s*ease(t/.001)*exp(-t*(open?18:68))*ease((.26-t)/.065));
    });
}
void arrange(){
    for(int b=0;b<=28;b+=2)strings(progression[b/2],b);
    for(int b=0;b<28;b++){
        auto& c=progression[b/2];
        for(int s=0;s<16;s++){
            double at=b*bar+s*beat/4+(s%2?.006:0);
            if(b>=2){
                const double pattern[]={.84,.68,1.,.58,.87,.70,1.,.76};
                bool lift=(s==14 && b%2==1)||(s==6 && b%4==2);
                pulse(at,c.low+(lift?12:0),pattern[s%8]*(b<4?.68:1));
            }
            if(s%2==0 && b<27){
                int pattern[]={0,1,2,1,0,1,3,1};
                int idx=pattern[s/2];
                if(b%2==1 && s==12)idx=2;
                if(b<4 && s%4==0)continue;
                if((b==11||b==19) && s>=8)continue;
                double v=(s%4==2?.048:.028)*(b<4?.76:1)*(b>=12 && b<=19?.84:1);
                bell(at+.002*noise(),c.top[idx],v,s%4==0?-.35:.33);
            }
            if(s%4==0 && b>=2 && !(b==27 && s>4))
                drum(at,(b<4?.65:1)*(s==0?1:.94));
            if((s==4||s==12) && b>=4 && b<27)
                backbeat(at+.008,.94+.048*noise());
            if(b>=4 && b<27 && s%2==0){
                bool off=s%4==2;
                tick(at+.003*noise(),(off?.113:.058)*(1+.08*noise()),off&&b>=8,off?-.23:.24);
            }
            if(b>=12 && b<24 && s%4==3)tick(at+.004,.044,false,.39);
        }
    }
    // Answer the same motif at different points in the chord cycle.
    for(int b:{8,16,24}){
        int t=b*4;
        line(t+.5,73,1.22,.071);
        line(t+2,76,.68,.062);
        line(t+3,80,1.74,.066,1);
        line(t+5.5,76,1.1,.063);
        line(t+7,73,1.48,.069);
        line(t+9,69,1.95,.067);
        if(b!=24){
            line(t+12,73,.73,.060);
            line(t+13,71,.81,.057);
            line(t+14,69,1.22,.061);
        }
    }
    line(48.5,69,2,.056); line(51,71,.63,.05);
    line(52,73,2.6,.062,2); line(55.5,71,2,.058);
    line(58,68,1.76,.053); line(60,64,2.4,.056);
    line(80.5,69,2,.057); line(83,71,1,.052);
    line(84,76,2.7,.060); line(87.5,71,1.25,.06);
    line(90,68,2,.056); line(92.5,71,2,.058);
    line(111,71,.78,.053); line(112,69,3.7,.065);
    drum(28*bar,.55);
    bell(28*bar,76,.044,-.22);
    bell(28*bar+beat*.5,81,.032,.21);
}
// Eight diffused delays with a Householder feedback matrix and high-frequency damping.
void room(){
    int lens[]={1499,1723,1999,2143,2381,2671,2897,3163};
    double memory[8][3200]={}, state[8]={};
    for(int i=0;i<frames;i++){
        double sum=0;
        Stereo in=send[i];
        for(int k=0;k<8;k++){
            state[k]+=.46*(memory[k][i%lens[k]]-state[k]);
            sum+=state[k];
        }
        for(int k=0;k<8;k++){
            double dry=(k%2?in.l:in.r)*(k%4<2?1:-1);
            memory[k][i%lens[k]]=dry+.79*(state[k]-sum*.25);
        }
        double l=state[0]+state[2]-state[5]-state[7],r=state[1]-state[3]+state[4]-state[6];
        mix[i]=mix[i]+Stereo{float(l),float(r)}*.23;
    }
}
void render(){
    int delay=round(.75*beat*sr);
    LP dl,dr;
    for(int i=0;i<frames;i++){
        double t=double(i)/sr;
        double since=t-floor(t/beat+1e-9)*beat;
        double pump=(t<2*bar || t>27.5*bar)?0:exp(-since*11);
        Stereo dry=theme[i]*1.28+arp[i]*1.4;
        Stereo tap=i>=delay?echoBus[i-delay].flip():Stereo{};
        tap={float(dl.run(tap.l,2850)),float(dr.run(tap.r,2850))};
        echoBus[i]=dry+tap*.34;
        Stereo keys=pad[i]*(1-.23*pump)+dry+tap*.32;
        send[i]=keys*.49+dry*.26+snare[i]*.48+hats[i]*.21;
        mix[i]=keys+kick[i]*.85+bass[i]*(.89*(1-.68*pump))+snare[i]*.93+hats[i]*1.8;
    }
    room();
    float peak=0;
    LP left,right,dcL,dcR;
    for(int i=0;i<frames;i++){
        double t=double(i)/sr,fade=ease(t/4.5)*ease((60.-1./sr-t)/6.);
        auto master=[&](double x,LP& dc,LP& tone){
            x-=dc.run(x,24);
            return float(fade*tanh(1.53*tone.run(x,11300)));
        };
        mix[i]={master(mix[i].l,dcL,left),master(mix[i].r,dcR,right)};
        peak=max(peak,max(abs(mix[i].l),abs(mix[i].r)));
    }
    for(auto& x:mix)x=x*(.73/peak);
    for(auto [name,track]:initializer_list<pair<const char*,Track*>>{
            {"pad",&pad},{"bass",&bass},{"arp",&arp},{"lead",&theme},
            {"kick",&kick},{"snare",&snare},{"hats",&hats},{"master",&mix}}){
        double power=0;
        for(auto x:*track)power+=.5*(x.l*x.l+x.r*x.r);
        fprintf(stderr,"%s RMS %.1f dBFS\n",name,10*log10(power/frames));
    }
    fwrite(mix.data(),sizeof(Stereo),frames,stdout);
}
int main(){makeTables();arrange();render();}
