#include <thread>
#include <iostream>
#include <vector>
#include <memory>
#include <unordered_set>
#include <fstream>
#include <random>
#include <algorithm>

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
        for(int j =0;j<graph[i].size();j++){
            cout<<graph[i][j];
        }
        cout<<'\n';
    }
}
    */

static std::random_device rd; 
    
    // 2. Создаем САМ ГЕНЕРАТОР (называем его gen). Он просто крутит "барабан" 
    // и выдает бесконечный поток случайных нулей и единиц на бешеной скорости.
static std::mt19937 gen(rd()); 
    
class Graph{
    
    vector<vector<int>> matrix;
    std::unordered_set<size_t> blocked_vertexes;
    
public:
    Graph(){};
    Graph(int start_size) : matrix(start_size){}
    Graph(int start_size,float p) : matrix(start_size){generate(p);}
    
    int rnd(int max = 0){
        if (max == 0){max = matrix.size();}
        return (rand()%(max+1));
    } 

    int get_count_vertex(){
        return matrix.size()- blocked_vertexes.size();
    }
    
    int get_edges_count(){ //for all Graph
        int count = 0;
        for (int i = 0; i < matrix.size();i++){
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
        if (u >= (int)matrix.size() or v >= (int)matrix.size()) {
            cout<<"Edge ("<<u<<" "<<v<<") cannot be added, out of range\n";
            return;
        }
        matrix[u].push_back(v);
        matrix[v].push_back(u);
        
    }
    
    void erase_vertex(int u){
        if(u < 0 or u >= (int)matrix.size()) return;
        blocked_vertexes.insert(u);
    }

    void check_loop(int u){
        //cout<<"\nlen "<<u<<' ' <<matrix[u].size()<<'\n';
        for(auto i = 0;i < matrix[u].size();){
            if (matrix[u][i] == u){matrix[u].erase(matrix[u].begin()+i); continue;}
            //cout<<"\nmatrix[u][v] = "<<matrix[u][i]<<'\n';
            i++;
        }
    }

    void pull(int u, int v){//  ...--> (u) <-- (v) <--...     (-->)      ...--> (u) <-- ...    
        if(blocked_vertexes.find(u) != blocked_vertexes.end() or blocked_vertexes.find(v) != blocked_vertexes.end()){
            cout<<"Cannot pull "<<u<<" and "<<v<<'\n';
            throw std::runtime_error("Vertexes were deleted before");
        }
        if (u == v) return;

        cout<<"\npull "<<u<<" and "<<v<<'\n';
        vector<int> merged;
        merged.reserve(matrix[v].size());
        for (int i : matrix[v]){
            if(blocked_vertexes.find(i) != blocked_vertexes.end()){
                continue;
            }
            for (int k = 0; k < (int)matrix[i].size(); k++){
                if(matrix[i][k] == v){matrix[i][k] = u;}
            }
            merged.push_back(i);
        }
        matrix[u].insert(matrix[u].end(), merged.begin(), merged.end());
        erase_vertex(v);
        check_loop(u);
        matrix[u].erase(
            std::remove_if(matrix[u].begin(), matrix[u].end(),
                [this](int x){
                    return blocked_vertexes.find(x) != blocked_vertexes.end();
                }),
            matrix[u].end());
    }
    void generate(float p){
        

    // 3. Задаем ПРАВИЛО ИГРЫ (распределение Бернулли). 
    // Мы говорим: "Эй, бери случайные биты из генератора, но выдавай мне true только в 30% случаев".
        std::bernoulli_distribution d(p); // 0.3 — это 30% вероятности
        for(int i = 0; i < matrix.size();i++){
            for (int  j = 0; j < matrix.size(); j++)
            {
                if(i == j) continue;
                if (d(gen)) add_edge(i,j);

            }
            
        }
    }
    

    int pull_random(){
        if (get_count_vertex() <= 2) return 1;
        std::uniform_int_distribution<> r(0, matrix.size()-1);
        int u,v;
        while (1)
        {
            u = r(gen);
            if(blocked_vertexes.find(u) == blocked_vertexes.end()) break;
        }
        while (1)
        {
            v = r(gen);
            if(blocked_vertexes.find(v) == blocked_vertexes.end() && u != v) break;
        }
        pull(u,v);    
        return 0;
    }

    int run_Karger(){
        while (get_count_vertex() > 2)
        {
            pull_random();
        }
        
        return 0;
    }
    
    Graph* copy(){
        Graph* tmp = new Graph();
        tmp->matrix = matrix;
        tmp->blocked_vertexes = blocked_vertexes;
        return tmp;

    }
    void printMatrix(std::fstream& file){
        cout<<"\n = = = MATRIX = = = \n";
        for(int i =0;i<matrix.size();i++){
            if(blocked_vertexes.find(i) != blocked_vertexes.end()){
            continue;
            }
            file<<i<<" | ";
            cout<<i<<" | ";
            for(int j = 0;j<matrix[i].size();j++){
                
                    cout<<matrix[i][j]<<" ";
                    file<<matrix[i][j]<<" ";
                
            }
            cout<<"\n";
            file<<"\n";
        }
        cout<<"\n = = = END = = = \n";
    }
    void printMatrix(){
        cout<<"\n = = = MATRIX = = = \n";
        for(int i =0;i<matrix.size();i++){
            if(blocked_vertexes.find(i) != blocked_vertexes.end()){
            continue;
            }
            
            cout<<i<<" | ";
            for(int j = 0;j<matrix[i].size();j++){
                
                    cout<<matrix[i][j]<<" ";
                
                
            }
            cout<<"\n";
            
        }
        cout<<"\n = = = END = = = \n";
    }
    

};



int main(){
    std::fstream file1("gui/gui1",std::ios::out);
    std::fstream file2("gui/gui2",std::ios::out);
    Graph y(10,0.15);
    
    y.printMatrix(file1);
    cout<<y.get_edges_count()<<'\n';
    
    y.run_Karger();
    
    
    y.printMatrix(file2);
    cout<<y.get_edges_count()<<' '<<y.get_count_vertex()<<'\n';
    file1.close();
    file2.close();
             
    return 0;
}
