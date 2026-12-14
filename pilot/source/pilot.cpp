#include "instruments.hpp"

// Scale degrees in the relative major. Each row has two eight-chord phrases.
struct Chart {int tonic; int chords[16]; int motif[8];};
const Chart pilotCharts[]={
 {57,{1,5,6,4, 1,3,4,5, 6,4,1,5, 2,4,5,1},{3,5,6,5,2,3,1,2}},
 {57,{6,2,4,5, 6,2,4,3, 4,5,3,6, 2,5,1,3},{6,1,2,3,5,3,2,1}},
 {62,{6,4,2,5, 6,4,1,5, 2,4,6,3, 4,1,5,6},{6,3,2,1,6,5,3,2}},
 {62,{1,2,6,5, 1,4,2,5, 6,5,1,4, 2,6,5,1},{1,5,3,2,6,5,1,3}},
 {55,{1,4,3,6, 2,5,1,5, 4,3,2,6, 4,5,3,1},{5,3,2,1,6,1,2,3}},
 {55,{6,2,5,1, 4,3,2,5, 1,4,3,6, 2,5,1,3},{3,2,6,5,3,5,1,2}},
 {60,{1,5,6,4, 1,3,2,5, 4,1,6,5, 2,4,5,1},{2,3,5,6,3,1,5,2}},
 {60,{4,1,2,6, 4,1,5,6, 2,3,4,1, 6,5,1,4},{1,5,6,3,1,2,5,3}}
};
#include "../../hour/score.hpp"
int chapter=-1;
const Chart& chart(){return chapter<0?pilotCharts[song]:coast[chapter];}
int degree(int d){
    static const int scale[]={0,2,4,5,7,9,11};
    return chart().tonic+scale[(d-1)%7]+12*((d-1)/7);
}
int span(int n,int floorKey){return floorKey+(n-floorKey+120)%12;}
int chordAt(int b){
    int unit=song>=Air?4:2;
    int i=b/unit;
    if(i>=16)i=(i+((i/16)%2?4:0))%16;
    return chart().chords[i];
}
int chordTone(int c,int v){
    int offsets[]={0,2,4,6,8};
    // Use a sixth in place of the leading tone on the tonic in the brighter tracks.
    if(v==3 && c==1 && (song==Neon||song==Minimal||song==Rain))return degree(c+5);
    if(v==4 && c==3)return degree(c+7);
    return degree(c+offsets[v]);
}
void harmony(int b,int c,double dur,double lift){
    double t=b*bar;
    double levels[]={.021,.012,.018,.009,.016,.011,.033,.027};
    double colors[]={1750,810,1340,690,1100,550,1330,790};
    for(int j=0;j<5;j++){
        int key=span(chordTone(c,j),j==0?47:j==4?65:55);
        double amp=levels[song]*(.75+.25*lift)*(j==0?.83:j==4?.71:1.);
        if(song==Minimal && j==4)continue;
        clouds(t+j*.014,key,dur,amp,(j-2)*.12,colors[song]*(.75+.35*lift));
    }
    if(song>=Air){
        bottom(t,span(degree(c),33),dur+.9,song==Air?.066:.058);
        clouds(t+.05,span(degree(c+4),66),dur,.014,.14,1400);
    }
}
void chordHit(int c,double t,Voice v,double dur,double gain){
    for(int j=0;j<5;j++){
        int key=span(chordTone(c,j),j==0?48:j==4?65:55);
        note(v,t+.009*j,key,dur,gain*(1+.092*rnd()),(j-2)*.13);
    }
}
void rhythm(int b,double t,int root,double lift,bool start,bool last){
    bool thin=lift<.5;
    int fifth=root+7;
    for(int s=0;s<16;s++){
        double swing=song==LoFi?.151:song==House?.076:song==Down?.06:.022;
        double at=t+(s+(s%2)*swing)*beat/4;
        double human=at+rnd()*(song==LoFi?.008:.0023);
        bool on=s%4==0,off=s%4==2;
        bool fill=b%8==7;
        if(song==Neon){
            double pattern[]={.72,.57,.96,.61,.76,.58,.9,.63};
            int octave=(s==14 && b%2==1)||(s==6 && b%4==2)?12:0;
            if(!thin||s%2==0)bottom(at,root+octave,beat*(thin?.46:.262),.155*pattern[s%8]);
            if(on&&(!thin||s%8==0))kick(at,.32);
            if(s%8==4&&!start)snap(human+.007,.214,false);
            if(s%2==0&&!thin)hat(human,off?.148:.094,off?20:63,off?.23:-.18);
        }else if(song==House){
            if(on&&(!thin||s==0))kick(at,.361);
            if(!thin&&s%8==4)snap(at+.009,.231,true);
            if(off)hat(human,.205*lift,19,-.24);
            if(s%2==1&&!thin)hat(human,.087,78,.35);
            if((s==3||s==9||s==15)&&b%4<2&&!thin)rim(human,.09,.29);
            if(s==2||s==6||s==9||s==11||s==14){
                int k=s==11?fifth:s==14&&b%2?root+12:root;
                if(!thin||off)bottom(at,k,beat*(s==2?.79:s==6?.51:.39),.177);
            }
        }else if(song==Techno){
            if(on&&(!thin||s%8==0))kick(at,.335);
            if(!on&&(!thin||off))bottom(at,s==15&&b%2?fifth:root,.246*beat,off?.182:.108);
            if(s%8==4&&!thin)snap(at,.165,true);
            if(!thin&&off)hat(at,.18,22,.24);
            if(lift>.77&&s%2)hat(human,.10,65,-.32);
            if(fill&&s==11)rim(at,.076,-.3);
        }else if(song==Minimal){
            if(s==0||s==10||(!thin&&(s==4||s==12)))kick(at,.265);
            if(s==0||s==7||s==11)bottom(at,s==7&&b%2?fifth:root,s==0?1.24*beat:.55*beat,.16);
            if(s==4||s==12)rim(human,.16,-.19);
            if((s+3*b)%5==0)hat(human,.137,57,.36);
            if(off&&!thin)hat(human,.086,31,-.25);
        }else{
            bool jazz=song==LoFi;
            if(s==0||s==(jazz?7:6)||(!thin&&(s==(jazz?10:8)||(b%2&&s==14))))
                kick(human,.331*(s==0?1:.83));
            if(s==0||s==(jazz?7:6)||s==10||(fill&&s==14))
                bottom(at,s==10?(b%2?fifth:root+12):root,(s==0?1.43:s==10&&!fill?1.21:.53)*beat,.183);
            if(s%8==4)snap(human+(jazz?.029:.013),jazz?.173:.194,false);
            if(s%2==0)hat(human+((s%4==2&&jazz)?.041:0),off?.145:.105,off?45:69,.26);
            if(!thin && (s==3||s==11||s==15))hat(human,.093,78,-.28);
            if(fill&&s==15)rim(human,.06,-.33);
        }
        if(last && s==7)break;
    }
}
void phrases(int b,int c,double t,double lift){
    bool sparse=lift<.5;
    int phase=(b/8)%4;
    auto tone=[&](int j,int lo=65){return span(chordTone(c,j),lo);};
    auto hit=[&](double pos,Voice v,double dur,double gain){chordHit(c,t+pos*beat,v,dur*beat,gain);};
    int shape[]={0,2,1,4,3,1,2,1};
    if(song==Neon){
        for(int j=0;j<8;j++){
            if((sparse&&j%2==0)||(b%8==7&&j>=4))continue;
            int v=shape[(j+phase*2)%8];
            note(Wire,t+j*.5*beat,tone(v,70),.18,(j%2?.043:.027),j%2?.38:-.41);
        }
        if(b%4==0||b%4==1){
            int n=b%4;
            for(int j=0;j<3;j++){
                double when[]={.5,2.,3.};
                int id=(3*n+j+phase)%8;
                int key=span(degree(chart().motif[id]),66);
                if(j==2)key=tone(n==0?2:1,67);
                if(j==1&&n&&phase==2)continue;
                note(Saw,t+when[j]*beat,key,(j==0?1.11:j==1?.67:1.31)*beat,.072,.1);
            }
        }else if(b%4==2)note(Saw,t+beat,tone(1),1.36*beat,.058,-.1);
    }else if(song==House){
        if(!sparse){
            hit(.5,Organ,.4,.043);hit(b%2?1.75:2.5,Organ,.24,.037);
            if(b%2==0)hit(3.5,Organ,.26,.035);
        }
        if(b%2==0)hit(0,Keys,2.4,.044);
        if((b+phase)%4<2){
            int id=(b+phase)%4;
            note(Keys,t+1.5*beat,tone(id+2,69),.69,.075,.2);
            note(Keys,t+2.75*beat,tone(id+1,67),.58,.064,-.23);
            if(!id)note(Keys,t+3.5*beat,tone(0,65),.43,.066,.17);
        }
    }else if(song==Techno){
        int seq[]={0,2,1,2,4,3,1,2};
        for(int j=0;j<16;j++){
            if((16*b+j)%3!=0||(sparse&&j>6))continue;
            int idx=((16*b+j)/3+phase)%8;
            double cut=.16+.82*(.5+.5*wave((b+j/16.)/15.6));
            note(Acid,t+j*.25*beat,tone(seq[idx],idx==4?67:59),.26,.088,idx%2?.28:-.22,cut);
        }
        if(b%4==0||b%4==3)note(Flute,t+beat,tone(b%4==0?2:0,65),1.86*beat,.046,-.13);
        if(b%8==6)note(Glass,t+.5*beat,tone(1,72),1.2,.036,.18);
    }else if(song==Minimal){
        for(int s=0;s<16;s++){
            int p=(b*16+s)%7;
            if(p==0||p==3||(!sparse&&p==5)){
                int idx=shape[(s+b+phase)%8];
                note(Wood,t+s*beat/4,tone(idx,p==0?63:70),.21,p==0?.11:.069,.56*wave((s+b)*.31));
            }
        }
        if(b%4==0||b%4==3)hit(1.5,Organ,1.14,.024);
        if(b%4==1)note(Glass,t+2.5*beat,tone(4),.56,.051,.35);
    }else if(song==Down){
        int pattern[]={0,2,1,3,2,4};
        double timing[]={0,.75,1.5,2,2.75,3.5};
        for(int i=0;i<6;i++){
            if(sparse&&i%2)continue;
            note(Wire,t+timing[i]*beat,tone(pattern[(i+phase)%6],i%2?63:55),.33,.068,i%2?-.35:.29);
        }
        if(b%4==2)hit(.5,Keys,2,.033);
        if(b%4<=1){
            note(Flute,t+.39*beat,tone(b%2?1:2,66),1.6*beat,.053,.1);
            note(Flute,t+2.54*beat,tone(b%2?0:4,65),1.15*beat,.047,-.09);
        }
    }else if(song==LoFi){
        hit(.03,Keys,b%2?1.14:2.19,.065);
        if(!sparse)hit(b%2?2.56:3.04,Keys,.66,.043);
        if(b%4==0||b%4==1||b%8==7){
            int walk[]={2,3,1,4,0,1,3,2};
            for(int j=0;j<3;j++){
                double timing[]={.54,1.87,2.62};
                int id=walk[(j+phase+b)%8];
                note(Felt,t+timing[j]*beat,tone(id,67),beat*.6,.061,.24*rnd());
            }
        }
    }else{
        int high=(b/4+phase)%5;
        int idx=shape[(b+phase)%8];
        if(song==Air){
            if(b%2==0)note(Flute,t+beat,tone(high,60),3.6*beat,.037,-.24);
            note(Glass,t+(b%2?.52:2.)*beat,tone(idx,70),2.2,.046,.52*wave(.27*b));
            if(b%3==1)note(Glass,t+3*beat,tone(2,68),1.4,.032,-.4);
        }else{
            if(b%4==0)hit(0,Felt,2.9,.037);
            if(b%4!=3){
                note(Felt,t+.28*beat,tone(idx),1.9,.069,-.23);
                note(Felt,t+2.62*beat,tone(high,63),1.1,.057,.26);
            }
            if(b%4==3)note(Glass,t+.74*beat,tone(2,71),2,.029,.41);
        }
    }
}
#include "../../hour/phrases.hpp"
void ambience(){
    if(song!=LoFi && song!=Rain)return;
    for(int dir:{-1,1}){
        Filter lp,hp,a,b;
        double offset=rnd();
        put(bed,0,seconds,[&](double t){
            double n=rnd();
            double s=lp.run(n,4700)-hp.run(n,230);
            double dark=a.run(n,630)-b.run(n,87);
            double gust=.84+.11*wave(.035*t+offset)+.05*wave(.077*t);
            double level=song==Rain?.031:.0032;
            return pan(dir*.89)*((s+.94*dark)*level*gust);
        });
    }
    for(double t=.1;t<seconds;t+=(song==Rain?.035:.36)*(1.+.92*rnd())){
        double f=1200+835*rnd(),x=.5+.5*rnd(),len=song==Rain?.078:.014;
        Pair loc=pan(.95*rnd())*(song==Rain?.021:.012);
        put(bed,t,len,[&](double s){
            double u=s/len;
            double drop=wave(s*f*(1+.29*u))*.55+rnd()*.73;
            return loc*(x*drop*smooth(55*u)*exp(-6*u)*smooth(8*(1-u)));
        });
    }
    if(song==Rain)for(double t:{42.,117.,196.}){
        Filter a,b;
        put(bed,t,12.,[&](double u){
            double x=rnd();
            return pan(.3*wave(u*.09))*((a.run(x,116)-b.run(x,26))*.48*
                smooth(u/1.9)*smooth((12-u)/9.)*(.8+.2*wave(u*.29)));
        });
    }
}
void arrange(){
    // One unmetered bar at each end gives adjacent tracks room to crossfade.
    int unit=song>=Air?4:2;
    int count=int((seconds-7)/bar);
    int end=count-count%unit;
    int bridge=(end/8)*4;
    for(int b=0;b<end;b++){
        int c=chordAt(b),root=span(degree(c),29);
        double t=b*bar;
        bool rest=b>=bridge&&b<bridge+4;
        bool light=b<6||rest||b>=end-5;
        double lift=light?.42:(b/8)%3==1?.79:1.;
        if(b%unit==0)harmony(b,c,unit*bar,lift);
        if(song<Air&&b>=2&&b<end-1&&(!rest||b>=bridge+2))
            rhythm(b,t,root,lift,b<4,b==end-2);
        if(b>=1&&b<end-1&&(!rest||song>=Air||b==bridge+2)){
            if(chapter<0)phrases(b,c,t,lift);
            else coastPhrase(chapter,b,c,t,lift);
        }
        else if(b%2==0)chordHit(c,t+.08,Felt,1.5,.041);
    }
    int resolve=(song==House||song==Techno||song==LoFi)?6:song==Rain?4:1;
    if(chapter==15)resolve=1;
    harmony(end,resolve,seconds-end*bar,.65);
    chordHit(resolve,end*bar,Felt,2.6,.052);
    note(Glass,end*bar+beat,span(degree(resolve+4),68),1.75,.032,-.22);
    ambience();
}
void mixdown(){
    // Damped, alternating stereo echoes, then an eight-line feedback reverb.
    const double lengths[]={.75,.75,.75,.5,1.5,.75,1.5,1.25};
    int taps=round(lengths[song]*beat*rate);
    vector<Pair> echo(taps);
    int lens[]={1559,1777,2029,2273,2423,2797,3067,3343};
    double memory[8][3400]={},state[8]={};
    Filter left,right,dcL,dcR,delL,delR;
    double fb=song>=Air?.897:song==LoFi?.64:.78;
    double depth=song>=Air?.41:song==LoFi?.15:.23;
    double cutoff=song==LoFi?4700:song>=Air?7800:11700;
    double duck=0,peak=0;
    for(int i=0;i<N;i++){
        Pair delayed=echo[i%taps];
        Pair tap={float(delL.run(delayed.r,2660)),float(delR.run(delayed.l,2660))};
        echo[i%taps]=notes[i]+tap*(song==Minimal?.49:.34);
        Pair melody=notes[i]+tap*(song==Minimal?.44:song==LoFi?.16:.29);
        // Derive gain reduction from the kick and leave the drumless passages alone.
        duck=max(duck*.99968,clamp((abs(double(drums[i].l))-.135)*4.95,0.,1.));
        Pair dry=bed[i]*(1-.21*duck)+melody+low[i]*(1-.55*duck)+drums[i];
        Pair send=bed[i]*.39+melody*.67+drums[i]*(song==Neon?.21:.105);
        double sum=0;
        for(int k=0;k<8;k++){
            state[k]+=.43*(memory[k][i%lens[k]]-state[k]);
            sum+=state[k];
        }
        for(int k=0;k<8;k++){
            double input=(k%2?send.l:send.r)*(k%4<2?1:-1);
            memory[k][i%lens[k]]=input+fb*(state[k]-.25*sum);
        }
        Pair wet={float(state[0]+state[2]-state[5]-state[7]),
                  float(state[1]-state[3]+state[4]-state[6])};
        Pair m=dry+wet*depth;
        auto finish=[&](double x,Filter& dc,Filter& tone){
            x-=dc.run(x,26);
            return float(tanh(1.96*tone.run(x,cutoff)));
        };
        bed[i]={finish(m.l,dcL,left),finish(m.r,dcR,right)};
        peak=max(peak,double(max(abs(bed[i].l),abs(bed[i].r))));
    }
    if(!(peak>0 && peak<=1))exit(3);
    if(fwrite(bed.data(),sizeof(Pair),N,stdout)!=size_t(N))exit(4);
}
int main(int argc,char** argv){
    if(argc!=4 && argc!=5)return 2;
    song=atoi(argv[1]);beat=60./atof(argv[2]);bar=4*beat;seconds=atof(argv[3]);
    if(argc==5){
        chapter=song;
        if(chapter<0 || chapter>=int(size(coast)))return 2;
        song=chapter/2;
        loadBank(argv[4]);
    }
    if(song<0||song>7||beat<.4||beat>1||seconds<30||seconds>300)return 2;
    N=round(rate*seconds);rng.seed(7561+(chapter<0?song:100+chapter));
    for(Bus* bus:{&bed,&low,&notes,&drums})bus->resize(N);
    initWaves();arrange();mixdown();
}
