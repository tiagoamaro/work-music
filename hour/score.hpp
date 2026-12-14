// Relative major, two harmonic phrases and an eight-note melodic cell per chapter.
const Chart coast[] = {
 {55,{1,2,4,1, 6,5,4,2, 3,6,2,5, 4,2,5,1},{5,6,3,2,1,3,2,5}},
 {60,{6,4,1,3, 4,2,6,5, 2,3,4,6, 1,5,2,4},{3,1,6,5,2,1,3,5}},
 {60,{2,5,1,4, 2,6,3,4, 6,3,2,5, 1,4,5,3},{2,3,5,3,6,5,1,2}},
 {58,{6,3,4,2, 6,1,2,5, 4,1,5,3, 2,4,3,6},{6,5,2,3,1,3,2,6}},
 {58,{6,5,2,4, 6,1,4,3, 2,6,4,1, 5,2,3,6},{1,2,6,3,5,3,2,6}},
 {53,{4,6,3,5, 2,4,1,6, 4,3,6,1, 2,5,4,6},{3,5,1,2,6,3,5,6}},
 {53,{1,3,6,2, 4,1,2,5, 6,2,5,3, 4,6,5,1},{5,2,1,6,3,5,2,3}},
 {60,{4,2,3,6, 1,5,2,4, 6,3,5,1, 2,6,4,1},{6,3,2,5,3,1,2,1}},
 {60,{1,6,2,4, 3,5,1,2, 4,5,3,6, 2,4,5,1},{1,3,6,2,5,2,3,1}},
 {55,{6,1,4,3, 2,6,5,4, 1,2,3,6, 4,2,5,1},{6,5,3,1,2,5,3,2}},
 {55,{2,4,3,6, 2,5,1,3, 4,6,2,5, 3,1,4,6},{2,5,6,3,1,2,1,6}},
 {62,{6,4,2,3, 1,6,5,2, 4,3,6,5, 2,1,3,6},{3,6,5,2,3,1,2,6}},
 {62,{1,4,6,3, 4,2,1,5, 6,1,2,4, 3,6,5,1},{1,5,2,3,6,3,5,1}},
 {57,{4,1,5,2, 6,3,4,1, 2,4,6,5, 1,3,2,1},{5,3,1,2,6,1,3,2}},
 {57,{2,6,4,1, 5,3,6,4, 1,2,5,6, 3,2,1,4},{2,1,3,5,1,6,5,3}},
 {55,{1,2,4,1, 6,3,2,5, 4,1,6,2, 3,4,5,1},{5,6,3,2,1,3,2,1}}
};

#include <fstream>
enum Instrument { Piano, Harp, Marimba, Cello };
struct Sample { int key; float peak; Bus frames; };
vector<Sample> bank[4];
void loadBank(const char* path){
    ifstream in(path,ios::binary);
    int id,key,size;
    float peak;
    while(in.read((char*)&id,4)){
        in.read((char*)&key,4);
        in.read((char*)&size,4);
        in.read((char*)&peak,4);
        if(!in || id<0 || id>=4 || size<2 || size>rate*60 || !(peak>0))exit(5);
        bank[id].push_back({key,peak,Bus(size)});
        if(!in.read((char*)bank[id].back().frames.data(),size*sizeof(Pair)))exit(5);
    }
    for(auto& group:bank)if(group.empty())exit(5);
}
void play(Instrument id,double at,int key,double hold,double gain,double pos){
    const auto& group=bank[id];
    const auto& sample=*min_element(group.begin(),group.end(),[&](auto& a,auto& b){
        return abs(key-a.key)<abs(key-b.key);
    });
    double step=exp2((key-sample.key)/12.);
    double len=min(hold+.35,(sample.frames.size()-1)/(rate*step));
    Pair balance=pan(pos)*(gain/sample.peak);
    Filter left,right;
    put(notes,at,len,[&](double t){
        double x=t*rate*step;
        int i=int(x);
        Pair s=sample.frames[i]*(1-(x-i))+sample.frames[i+1]*(x-i);
        double env=smooth(t/.003)*smooth((len-t)/.35);
        return Pair{float(left.run(s.l,5400)*balance.l*env),
                    float(right.run(s.r,5400)*balance.r*env)};
    });
}
