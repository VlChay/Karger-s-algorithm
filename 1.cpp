#include <iostream>
#include <vector>
#include <memory>
#include <unordered_set>

#define LOG 0
using std::cout,std::vector;

    /*
using Graph = std::vector<std::vector<int>>;
#define Size 20
void addEdge(Graph& graph,int u, int v, bool ort = false){
    graph.at(u);
    
    graph[u].push_back(v);
    if(!ort) graph[v].push_back(u);
}
int addVertex(Graph& graph){

    std::vector<int> temp;
    graph.push_back(temp);
    
#if(LOG) 
    cout<<"add vertex: "<<graph.size()<<'\n';
#endif


    return graph.size();
}

void printGraph(Graph& graph, int size = Size){
    for(int i =0;i < size;i++){
        cout<<i<<" --> ";
        for(int j = 0;j<graph[i].size();j++){
            cout<<graph[i][j];
        }
        cout<<'\n';
    }
}
    */


    
class Graph{
    vector<vector<int>> matrix;
    std::unordered_set<size_t> blocked_vertexes;
public:
    Graph(int start_size) : matrix(start_size){}
    
    int rnd(int max = 0){
        if (max == 0){max = matrix.size();}
        return (rand()%(max+1));
    } 

    int get_count_vertex(){
        return matrix.size()-1 - blocked_vertexes.size();
    }
    
    int get_edges_count(){ //for all Graph
        int count = 0;
        for (int i = 1; i < matrix.size();i++){
            if(blocked_vertexes.find(i) == blocked_vertexes.end()){
                count+=matrix[i].size();
            }
        }
        return count;
        
    }
    
    int get_edges_count(int u){ // for vertex
        if(blocked_vertexes.find(u) != blocked_vertexes.end()){return 0;}
        return u<matrix.size()?matrix[u].size():0;
    }
    
    void add_vertex(){
        vector<int> temp;
        matrix.push_back(temp);
    }
    
    void add_edge(int u, int v){
        if (u > matrix.size() or v > matrix.size()) {
            cout<<"Edge ("<<u<<" "<<v<<") cannot be added, out of range\n";
            return;
        }
        matrix[u].push_back(v);
        matrix[v].push_back(u);
        
    }
    
    void erase_vertex(int u){
        if(u > matrix.size()) return;
        blocked_vertexes.insert(u);
    }

    void check_loop(int u){
        for(auto i = 0;i < matrix[u].size();i++){
            if (matrix[u][i] == u){matrix[u].erase(matrix[u].begin()+i);}
        }
    }

    void pull(int u, int v){//  ...--> (u) <-- (v) <--...     (-->)      ...--> (u) <-- ...    
        if(blocked_vertexes.find(u) != blocked_vertexes.end() or blocked_vertexes.find(v) != blocked_vertexes.end()){
            cout<<"Cannot pull "<<u<<" and "<<v<<'\n';
            throw std::runtime_error("Vertexes were deleted before");
            return;
        }
        
        for(auto i : matrix[v]){
            if(blocked_vertexes.find(i) != blocked_vertexes.end()){
                continue;
            }
            for (int k = 0; k < matrix[i].size(); k++){
                if(blocked_vertexes.find(k) != blocked_vertexes.end()){
                    continue;
                }
                if(matrix[i][k] == v){matrix[i][k] = u;}
                
            }
        }
        erase_vertex(v);
        check_loop(u);

    }

    void printMatrix(){
        cout<<"\n = = = MATRIX = = = \n";
        for(int i =1;i<matrix.size();i++){
            if(blocked_vertexes.find(i) != blocked_vertexes.end()){
            //continue;
            cout<<"b";
            }
            cout<<i<<" | ";
            for(int j = 0;j<matrix[i].size();j++){
                
                    cout<<matrix[i][j]<<" - ";
                
            }
            cout<<"\n";
        }
        cout<<"\n = = = END = = = \n";
    }
    

};



int main(){
    Graph y(5);
    y.add_vertex();
    y.add_vertex();
    y.add_edge(5,1);
    y.add_edge(5,2);
    y.add_edge(5,3);
    y.printMatrix();
    cout<<y.get_edges_count()<<'\n';
    y.erase_vertex(3);
    y.pull(1,5);
    y.printMatrix();
    cout<<y.get_edges_count()<<'\n';
          
    return 0;
}