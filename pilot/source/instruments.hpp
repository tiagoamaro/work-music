// All instruments are generated at 48 kHz from oscillators, noise and delay lines.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>
using namespace std;
constexpr int rate=48000;
constexpr double tau=6.283185307179586;
struct Pair {
    float l=0,r=0;
    Pair operator*(double k)const{return {float(l*k),float(r*k)};}
    Pair operator+(Pair a)const{return {l+a.l,r+a.r};}
};
using Bus=vector<Pair>;
Bus bed, low, notes, drums;
mt19937 rng;
double rnd(){return double(rng())/2147483648.-1.;}
double freq(double pitch){return 440.*exp2((pitch-69)/12);}
double smooth(double u){u=clamp(u,0.,1.);return u*u*(3.-2.*u);}
Pair pan(double p){p=clamp(p,-1.,1.);return {float(sqrt(1-p)),float(sqrt(1+p))};}
struct Filter {
    double last=0;
    double run(double x,double cutoff){
        last+=(1-exp(-tau*cutoff/rate))*(x-last);return last;
    }
};
constexpr int sizeTable=8192;
double tables[6][sizeTable+1];
void initWaves(){
    for(int n=0;n<6;n++)for(int i=0;i<=sizeTable;i++){
        for(int h=1;h<=(1<<n);h++)
            tables[n][i]+=sin(tau*h*i/sizeTable)*exp(-1.02*(h-1)/(1<<n))/h;
    }
}
inline double wave(double ph,int n=0){
    double v=(ph-floor(ph))*sizeTable;
    int j=int(v);
    return tables[n][j]+(tables[n][j+1]-tables[n][j])*(v-j);
}
int song,N;
double beat,bar,seconds;
enum Style { Neon,House,Techno,Minimal,Down,LoFi,Air,Rain };
template<class F> void put(Bus& track,double at,double duration,F synth){
    int begin=round(at*rate),count=min(int(duration*rate),N-begin);
    for(int i=0;i<count;i++){
        Pair x=synth(double(i)/rate);
        if(i+begin>=0)track[i+begin]=track[i+begin]+x;
    }
}
// Slowly moving stereo string, tape choir and glass pad voicings.
void clouds(double at,int midi,double length,double gain,double place,double brightness){
    double rise=song>=Air?1.9:song==Techno?.73:.29;
    double fall=song>=Air?2.6:1.08;
    for(int sign:{-1,1}){
        double ph=rnd(),d=rnd(),f=freq(midi+sign*.071+.014*rnd())/rate;
        Pair position=pan(place+sign*.61)*gain;
        Filter a,b;
        put(bed,at,length+fall,[&](double t){
            ph+=f*(1+.0015*wave(.17*t+d)+.00049*wave(4.25*t+d));
            double swell=.72+.13*wave(.083*t+d)+.15*wave(.036*t+.4*d);
            double cut=brightness*(.7+.36*wave(.08*t+d)+.23*swell);
            double x;
            if(song==Air)x=.75*wave(ph+.087*wave(ph*2+.19*wave(t*.18+d)))+.29*wave(2*ph,2);
            else if(song==Rain)x=.73*wave(ph,2)+.31*wave(1.996*ph)+.12*wave(3*ph);
            else if(song==Down)x=.86*wave(ph,4)+.25*wave(ph*2.004,3);
            else x=wave(ph,4)+.15*wave(ph*1.5);
            double shape=smooth(t/rise)*smooth((length+fall-t)/(fall+rise*.26));
            return position*(shape*swell*b.run(a.run(x,cut),cut*1.73));
        });
    }
}
enum Voice { Saw,Keys,Organ,Glass,Wood,Wire,Flute,Acid,Felt };
void note(Voice v,double at,int pitch,double dur,double gain,double pos=0,double color=1){
    double f=freq(pitch),ph=0,d=rnd();
    Pair p=pan(pos)*gain;
    Filter fil,fil2;
    double tail=v==Organ?.085:v==Wood?.23:v==Glass?1.6:v==Felt?1.9:v==Keys?.6:.35;
    double attack=v==Flute?.14:v==Saw?.044:v==Glass?.028:v==Felt?.012:.004;
    put(notes,at,dur+tail,[&](double t){
        double drift=(v==Saw||v==Flute)?.0035*wave(t*4.7+d)*smooth(t/.34):0.;
        if(song==LoFi)drift+=.0028*wave((at+t)*.42)+.0009*wave((at+t)*5.2);
        ph+=f/rate*(1.+drift);
        double x=0;
        switch(v){
        case Saw:
            x=.5*wave(ph,3)+.35*wave(ph*1.004,3)+.28*wave(ph*.5);
            x=fil.run(x,1200+1550*exp(-10*t));break;
        case Keys: {
            double tine=wave(ph*3.001)*(.14+.58*exp(-8*t))*color;
            x=(.76*wave(ph+.14*tine)+.21*wave(2.005*ph)+.11*wave(ph*4.01)*exp(-3*t))
               *exp(-1.32*t)*(.94+.06*wave(4.6*t+d));break;
        }
        case Organ:
            x=(.64*wave(ph)+.29*wave(2*ph)+.17*wave(3*ph)+.11*wave(4*ph))
                *(.54+.46*exp(-10*t));break;
        case Glass:
            x=(.84*wave(ph+.068*wave(2.007*ph)*exp(-4*t))+.16*wave(2.001*ph)+
               .16*wave(3.984*ph)*exp(-1.6*t))*exp(-1.55*t);break;
        case Wood:
            x=.88*wave(ph+.065*exp(-55*t)*wave(3*ph))*exp(-10*t)
             +.37*wave(3.96*ph)*exp(-28*t)+.21*wave(ph*7.7)*exp(-49*t);break;
        case Wire:
            x=(.63*wave(ph,2)+.37*wave(1.003*ph)+.19*wave(ph*3.003)*exp(-5*t))*exp(-3.25*t);
            x=fil.run(x,1100+3900*exp(-18*t));break;
        case Flute:
            x=wave(ph+.051*wave(ph*2))* (.86+.14*wave(4.65*t+d))
                +.15*wave(ph*1.998)+.044*fil.run(rnd(),1900);break;
        case Acid: {
            double cutoff=375+3900*color*exp(-t*13);
            double ramp=wave(ph,4)-.57*wave(ph+.33,4);
            x=fil2.run(fil.run(ramp,cutoff),cutoff)*exp(-6*t);break;
        }
        case Felt:
            x=(.54*wave(ph)+.33*wave(ph*1.0026)+.25*wave(ph*2.0017)*exp(-.8*t)+
               .14*wave(ph*3.004)*exp(-2.3*t)+.07*wave(ph*5.02)*exp(-6*t))
                *exp(-.67*t);break;
        }
        return p*(x*smooth(t/attack)*smooth((dur+tail-t)/tail));
    });
}
void bottom(double at,int pitch,double dur,double vol){
    double f=freq(pitch),ph=0;
    Filter f1,f2;
    put(low,at,dur,[&](double t){
        ph+=f/rate*(1+.012*exp(-45*t));
        double x;
        if(song==Neon||song==Techno){
            double cutoff=180+(song==Neon?1050:520)*exp(-25*t);
            x=f2.run(f1.run(.77*wave(ph,5)+.24*wave(2*ph,4),cutoff),cutoff*1.62);
            x=.83*tanh(1.22*x)+.25*wave(ph);
        }else if(song==LoFi||song==Down){
            x=(wave(ph)+.36*wave(2*ph)*exp(-2*t)+.2*wave(3*ph)*exp(-7*t))*exp(-1.7*t);
        }else if(song>=Air){
            x=.8*wave(ph)+.18*wave(ph*2.002);
        }else{
            x=tanh(1.15*wave(ph+.043*wave(ph)*exp(-3*t))+.32*wave(2*ph))+
              .18*wave(ph*3)*exp(-9*t);
        }
        double attack=song>=Air?1.2:.006;
        double release=song>=Air?1.5:min(dur*.42,.075);
        return pan(0)*(vol*x*smooth(t/attack)*smooth((dur-t)/release));
    });
}
void kick(double at,double vol){
    double base= song==House?46.25:song==Techno?49:song==LoFi?58:52;
    double decay=song==Techno?8.7:song==Minimal?15:song==LoFi?14:11;
    Filter click;
    put(drums,at,.52,[&](double t){
        double phase=base*t+1.96*(1-exp(-64*t))+.49*(1-exp(-540*t));
        double y=tanh(1.62*wave(phase))*exp(-t*decay)+.61*click.run(rnd(),3800)*exp(-345*t);
        return pan(0)*(vol*y*smooth(t/.0011)*smooth((.52-t)/.1));
    });
}
void snap(double at,double vol,bool clap){
    Filter l,h,m;
    double body=song==Down?195:song==LoFi?169:181;
    put(drums,at,.34,[&](double t){
        double n=rnd(),mid=m.run(n,3550)-l.run(n,700);
        double air=h.run(n,8300)-m.last;
        double flap=t<.034?exp(-fmod(t,.011)*195):0;
        double noise=clap?mid*(1.8*flap+.98*exp(-14*t))+air*.86*exp(-18*t)
                         :(1.56*mid+1.46*air)*exp(-15*t);
        double ph=body*t+.93*(1-exp(-68*t));
        double skin=(.64*wave(ph)+.28*wave(ph*1.66))*exp(-22*t);
        return pan(.05)*((noise+skin*(clap?.18:1.))*vol*smooth(t/.001)*smooth((.34-t)/.122));
    });
}
void hat(double at,double vol,double decay,double pos){
    Filter lp,hp;
    put(drums,at,.38,[&](double t){
        double n=rnd()+.11*(wave(6383*t)+wave(5139*t)+wave(7521*t));
        double s=lp.run(n,11500)-hp.run(n,4420);
        return pan(pos)*(vol*s*exp(-decay*t)*smooth(t/.0024)*smooth((.38-t)/.08));
    });
}
void rim(double at,double vol,double pos){
    Filter f;
    put(drums,at,.14,[&](double t){
        double s=.46*wave(435*t)+.34*wave(967*t)+.25*wave(1530*t)+.68*f.run(rnd(),3650);
        return pan(pos)*(s*vol*exp(-44*t)*smooth(t/.0008)*smooth((.14-t)/.02));
    });
}
