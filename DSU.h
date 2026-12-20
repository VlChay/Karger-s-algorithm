#ifndef DSU_H
#define DSU_H

#include <vector>
#include "Graph.h"

struct DSU
{
    vector<int> DSU_size , parrent;
    Graph& base;
    int curr_c_vertexes;
    int dummy_rand = 0;

    DSU(int n, Graph& gbase);

    bool isConnected(int u, int v);
    int getParrent(int u);
    void connect(int u,int v);

   /* int process(){
        int start_vertexes = base.get_count_vertex(),
            curr_vertexes = 0;
        vector<int> acceptabel_vertexes(parrent.size()-1);
        for(int i =0; i < acceptabel_vertexes.size();i++){
            acceptabel_vertexes[i] = i;
        }

        int set_u = get_rand(0,acceptabel_vertexes.size() - 2);
        
        int u = acceptabel_vertexes.at(get_rand(0, acceptabel_vertexes.size()-1));
        std::swap(acceptabel_vertexes.back(),*std::find(acceptabel_vertexes.begin(),acceptabel_vertexes.end(),u));
        acceptabel_vertexes.pop_back();
        
        for(int i = 0; i < set_u - 1;i++){
            int con = acceptabel_vertexes.at(get_rand(0,acceptabel_vertexes.size()-1));


            connect(u,con);
            std::swap(acceptabel_vertexes.back(),*std::find(acceptabel_vertexes.begin(),acceptabel_vertexes.end(),con));
            acceptabel_vertexes.pop_back();
        }

        int v = acceptabel_vertexes.at(get_rand(0, acceptabel_vertexes.size()-1)),
            size_v = acceptabel_vertexes.size();

        
        std::swap(acceptabel_vertexes.back(),*std::find(acceptabel_vertexes.begin(),acceptabel_vertexes.end(),v));
        acceptabel_vertexes.pop_back();

        for(int i = 0; i < size_v - 1; i++){
            
            connect(v,acceptabel_vertexes.at(i));
        }

        std::set<int> s(parrent.begin(),parrent.end()-1);
        //cout<<"\n\tsets: "<<s.size()<<'\n';
        
        /*
        cout<<"\nset: ";
        for (const auto& i : s) {
        std::cout << i << ' ';
        }
        cout<<"\n";
    

        if(s.size() != 2) return parrent.size();
        
        int root = parrent[0];
        int cut = 0;
        for(int i =0; i < parrent.size() - 1;i++){
            if(getParrent(i) == root){
                for(int j = 0; j < base.matrix[i].size();j++){
                    if(getParrent(base.matrix[i][j])!= root){cut++;}
                }
            }
        }

        if(cut == 0){
            cout<<"\nsets: ";
            for (const auto& i : s) {
            std::cout << i << ' ';
            }
            cout<<"\nparrents: \n";
            for(int i = 0;i < parrent.size()-1;i++){
                cout<<parrent[i]<<"\n";
            }
        }

        //cout<<"\ncut: "<<cut<<"\n";
        return cut;
    }
    */

    int process();
    int new_process();
    
};

#endif
