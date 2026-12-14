// Each row gives sixteenth-note positions. A negative step leaves space.
void coastPhrase(int track,int b,int c,double t,double lift){
    static const int steps[][6]={
        {0,6,10,-1,-1,-1},{2,5,8,14,-1,-1},
        {2,6,11,14,-1,-1},{0,7,10,-1,-1,-1},
        {0,3,6,9,12,15},{2,6,8,11,14,-1},
        {0,5,10,13,-1,-1},{2,7,12,-1,-1,-1},
        {0,3,6,10,14,-1},{0,6,11,-1,-1,-1},
        {2,8,11,14,-1,-1},{0,7,10,-1,-1,-1},
        {0,9,-1,-1,-1,-1},{3,12,-1,-1,-1,-1},
        {1,7,12,-1,-1,-1},{0,6,10,-1,-1,-1}
    };
    static const Instrument lead[]={Harp,Piano,Marimba,Harp,Marimba,Piano,Cello,Marimba,
                                    Harp,Cello,Marimba,Piano,Harp,Piano,Harp,Piano};
    int phase=(b/8)%4;
    bool quiet=lift<.5 || b%8==7;
    Instrument voice=lead[track];
    int order[]={0,2,1,3,2,4};
    for(int j=0;j<6 && steps[track][j]>=0;j++){
        if((quiet && j%2) || (song>=Air && b%4==3))continue;
        int step=steps[track][j];
        double time=t+(step+(song==LoFi && step%2?.16:0))*beat/4;
        int lo=voice==Cello?48:voice==Marimba?57:60;
        int key=chordTone(c,order[(j+phase+b%2)%6]);
        if(b%4<2 && song!=Techno)key=degree(coast[track].motif[(3*b+j+phase)%8]);
        double hold=song>=Air?2.3:song==LoFi?1.2:.75;
        play(voice,time,span(key,lo),hold*beat,(j?.081:.108)*(.77+.23*lift),j%2?.23:-.18);
    }
    // Alternate a rolled voicing with a low answer, leaving the bridge open.
    if(b%2==0 && (song>=Down || phase==1 || phase==3)){
        Instrument backing=voice==Piano?Harp:Piano;
        for(int j=0;j<4;j++)
            play(backing,t+.023*j,span(chordTone(c,j),j?53:45),beat*2.7,.045,(j-2)*.14);
    }else if(!quiet && b%4==3 && song<Air){
        play(Cello,t+1.5*beat,span(degree(c),43),.64,.092,-.2);
        play(Cello,t+3*beat,span(degree(c+4),45),.5,.064,.17);
    }
    if(song>=Air && b%4==0)play(Piano,t,span(degree(c),36),4*beat,.078,0);
    if(phase==2 && !quiet && song!=Minimal)phrases(b,c,t,lift);
}
