#include "DSU.h"
#include "globals.h"

DSU::DSU(int n, Graph& gbase) : DSU_size(n+1), parrent(n+1),base(gbase), curr_c_vertexes(n){
    for(int i = 0;i < n;i++){
        parrent[i] = i;
    }
}

bool DSU::isConnected(int u, int v){
    return (getParrent(u) == getParrent(v));
}

int DSU::getParrent(int u){
    if (u == parrent[u]){
        return u;
    }
    return parrent[u] = getParrent(parrent[u]);
}

void DSU::connect(int u,int v){
    u = getParrent(u);  v = getParrent(v);
    if(u == v) return;

    if(DSU_size[u] < DSU_size[v])
        std::swap(u,v);

    DSU_size[u] += DSU_size[v];
    parrent[v] = parrent[u];

}

int DSU::process(){
    int sq = base.matrix.size();
    while (sq > 2)
    {
        int u = get_rand(0, base.matrix.size()-1);
        int v = get_rand(0, base.matrix.size()-1);
        //int v = base.matrix[u][get_rand(0, base.matrix[u].size()-1)];
        //std::set<int> q(parrent.begin(),parrent.end()-1);
        //cout<<"\n\tsets: "<<q.size()<<' '<<u<<' '<<v <<'\n';
        //if(q.size()<=2){break;}
        if(u == v or getParrent(u) == getParrent(v)) {dummy_rand++;  continue;}
        if(base.is_connected(u,v)){ connect(u,v); sq--;}
        else{dummy_rand++;}

    }


    //std::set<int> q(parrent.begin(),parrent.end()-1);
    /*cout<<"\n\tsets: "<<q.size()<<'\n';
    
    cout<<"\nparrents: \n";
        for(int i = 0;i < parrent.size()-1;i++){
            cout<<i<<' '<<parrent[i]<<"\n";
        }*/
    int root = getParrent(0);
    int cut = 0;
    for(int i =0; i < parrent.size() - 1;i++){
        if(getParrent(i) == root){
            for(int j = 0; j < base.matrix[i].size();j++){
                if(getParrent(base.matrix[i][j]) != root){cut++;}
            }
        }
    }

    return cut;
}

int DSU::new_process(){
     
    if(curr_c_vertexes == 2){
        int root = getParrent(0);
        int cut = 0;
        for(int i =0; i < parrent.size() - 1;i++){
            if(getParrent(i) == root){
                for(int j = 0; j < base.matrix[i].size();j++){
                    if(getParrent(base.matrix[i][j]) != root){cut++;}
                }
            }
        }
        return cut;   
    }
    else{

    

    
        int sq = curr_c_vertexes / 1.414;
        while (curr_c_vertexes > sq)
        {
            int u = get_rand(0, base.matrix.size()-1);
            int v = get_rand(0, base.matrix.size()-1);
        
            if(u == v or getParrent(u) == getParrent(v)) {dummy_rand++;  continue;}
            if(base.is_connected(u,v)){ connect(u,v); curr_c_vertexes--;}
            else{dummy_rand++;}

        }
        DSU* tmp1 = new DSU(curr_c_vertexes,base);
        tmp1->curr_c_vertexes = curr_c_vertexes;
        tmp1->DSU_size = DSU_size;
        tmp1->parrent = parrent;

        DSU* tmp2 = new DSU(curr_c_vertexes,base);
        tmp2->curr_c_vertexes = curr_c_vertexes;
        tmp2->DSU_size = DSU_size;
        tmp2->parrent = parrent;

        int res = std::min(tmp1->new_process(),tmp2->new_process());    
        delete tmp1;
        delete tmp2;
        return res;

    }
}
