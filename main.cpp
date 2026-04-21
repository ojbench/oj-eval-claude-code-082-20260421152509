#include <bits/stdc++.h>
#include "LinkedHashMap.hpp"
using namespace std;

static bool is_int(const string &s){
    if(s.empty()) return false;
    size_t i = 0; if(s[0]=='-'||s[0]=='+') i=1; if(i>=s.size()) return false; for(; i<s.size(); ++i){ if(!(s[i]>='0'&&s[i]<='9')) return false; }
    return true;
}

static int to_int(const string &s){
    long long x = 0; bool neg = false; size_t i = 0; if(s[0]=='-'||s[0]=='+'){ neg = s[0]=='-'; i=1; }
    for(; i<s.size(); ++i){ x = x*10 + (s[i]-'0'); }
    return neg ? -int(x) : int(x);
}

static bool is_time_token(const string &s){
    return s=="TIME"||s=="time"||s=="t"||s=="T"||s=="true"||s=="True"||s=="1";
}
static bool is_index_token(const string &s){
    return s=="INDEX"||s=="index"||s=="dict"||s=="D"||s=="d"||s=="i"||s=="I"||s=="false"||s=="False"||s=="0";
}

static void handle_ask_fn(LinkedHashMap &mp, int k){
    vector<string> v = mp.ask(k);
    for(size_t i=0;i<v.size();++i){ if(i) cout<<' '; cout<<v[i]; }
    cout<<"\n";
}

static void handle_foreach_fn(LinkedHashMap &mp){
    vector<Data> all = mp.forEach();
    for(size_t i=0;i<all.size();++i){
        cout<<all[i].key<<' '<<all[i].value<<"\n";
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string t1; if(!(cin>>t1)) return 0;
    int len = 0; bool byTime = true; long long m = -1;

    if(t1=="init"){
        string t2; string t3; string t4;
        if(!(cin>>t2)) return 0; // len
        len = to_int(t2);
        if(cin>>t3){
            if(is_time_token(t3)) byTime = true; else if(is_index_token(t3)) byTime = false; else if(is_int(t3)) m = to_int(t3);
        }
        if(cin>>t4){
            if(m<0 && is_int(t4)) m = to_int(t4);
            else if(is_time_token(t4)) byTime = true; else if(is_index_token(t4)) byTime = false;
        }
    }else if(is_int(t1)){
        len = to_int(t1);
        string t2, t3;
        if(cin>>t2){
            if(is_time_token(t2)) byTime = true; else if(is_index_token(t2)) byTime = false; else if(is_int(t2)) m = to_int(t2);
        }
        if(cin>>t3){
            if(m<0 && is_int(t3)) m = to_int(t3);
            else if(is_time_token(t3)) byTime = true; else if(is_index_token(t3)) byTime = false;
        }
    }else{
        return 0;
    }

    LinkedHashMap mp(len, byTime);

    long long processed = 0;
    while(true){
        if(m>=0 && processed>=m) break;
        string cmd; if(!(cin>>cmd)) break;
        if(cmd=="insert"||cmd=="i"||cmd=="1"){
            int k; string v; if(!(cin>>k>>v)) break; mp.insert(k,v);
        }else if(cmd=="remove"||cmd=="r"||cmd=="2"){
            int k; string v; if(!(cin>>k>>v)) break; mp.remove(k,v);
        }else if(cmd=="ask"||cmd=="a"||cmd=="3"){
            int k; if(!(cin>>k)) break; handle_ask_fn(mp,k);
        }else if(cmd=="foreach"||cmd=="forEach"||cmd=="f"||cmd=="4"){
            handle_foreach_fn(mp);
        }else if(cmd=="init"){
            string t2, t3, t4; if(!(cin>>t2)) break; int nlen = to_int(t2); bool nByTime = true; long long nm = -1;
            if(cin>>t3){ if(is_time_token(t3)) nByTime=true; else if(is_index_token(t3)) nByTime=false; else if(is_int(t3)) nm = to_int(t3); }
            if(cin>>t4){ if(nm<0 && is_int(t4)) nm = to_int(t4); else if(is_time_token(t4)) nByTime=true; else if(is_index_token(t4)) nByTime=false; }
            mp.~LinkedHashMap(); new(&mp) LinkedHashMap(nlen, nByTime);
            len = nlen; byTime = nByTime; m = nm; processed = 0; continue;
        }else{
            string rest; getline(cin, rest);
        }
        processed++;
    }
    return 0;
}
