#include "Graph.h"
#include "globals.h"

Graph::Graph(std::fstream& file){
    std::vector<std::pair<int, int>> edges;
    int max_vertex = -1;
    std::string line;

    while (std::getline(file, line)){
        size_t sep = line.find('|');
        if (sep == std::string::npos) continue;

        std::istringstream left(line.substr(0, sep));
        int u;
        if (!(left >> u)) continue;
        max_vertex = std::max(max_vertex, u);

        std::istringstream right(line.substr(sep + 1));
        int v;
        while (right >> v){
            max_vertex = std::max(max_vertex, v);
            edges.push_back({u, v});
        }
    }

    for (int i = 0; i <= max_vertex; i++){
        add_vertex();
        int n = edges.size();
        matrix[i].reserve(n/2+1);

    }
    C = vector<vector<bool>>(max_vertex+1, vector<bool>(max_vertex+1,false));
    for (auto& [u, v] : edges){
        add_edge(u, v);
        C[u][v] = true;
        C[v][u] = true;
        /*if (std::find(matrix[u].begin(), matrix[u].end(), v) == matrix[u].end()){
        }*/
    }
}

int Graph::rnd(int max){ // USELESS
    if (max == 0){max = matrix.size();}
    return (rand()%(max+1));
}

int Graph::get_count_vertex(){
    return matrix.size()- blocked_vertexes.size();
}

int Graph::get_edges_count(){ //for all Graph
    int count = 0;
    for (int i = 0; i < matrix.size();i++){
        if(blocked_vertexes.find(i) == blocked_vertexes.end()){
            count+=matrix[i].size();
        }
    }
    return count / 2;

}

int Graph::get_edges_count(int u){ // for vertex
    if(blocked_vertexes.find(u) != blocked_vertexes.end()){return 0;}
    return u<matrix.size()?matrix[u].size():0;
}

void Graph::add_vertex(){
    vector<int> temp;
    matrix.push_back(temp);
}

void Graph::add_edge(int u, int v){
    if (u >= (int)matrix.size() or v >= (int)matrix.size()) {
        cout<<"Edge ("<<u<<" "<<v<<") cannot be added, out of range\n";
        return;
    }
    matrix[u].push_back(v);
    matrix[v].push_back(u);

}

void Graph::erase_vertex(int u){
    if(u < 0 or u >= (int)matrix.size()) return;
    blocked_vertexes.insert(u);
}

void Graph::check_loop(int u){
    //cout<<"\nlen "<<u<<' ' <<matrix[u].size()<<'\n';
    for(auto i = 0;i < matrix[u].size();){
        if (matrix[u][i] == u){matrix[u].erase(matrix[u].begin()+i); continue;}
        //cout<<"\nmatrix[u][v] = "<<matrix[u][i]<<'\n';
        i++;
    }
}

void Graph::pull(int u, int v){//  ...--> (u) <-- (v) <--...     (-->)      ...--> (u) <-- ...
    if(blocked_vertexes.find(u) != blocked_vertexes.end() or blocked_vertexes.find(v) != blocked_vertexes.end()){
        cout<<"Cannot pull "<<u<<" and "<<v<<'\n';
        throw std::runtime_error("Vertexes were deleted before");
    }
    if (u == v) return;

    //cout<<"\npull "<<u<<" and "<<v<<'\n';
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

    /*matrix[u].erase(
        std::remove_if(matrix[u].begin(), matrix[u].end(),
            [this](int x){
                return blocked_vertexes.find(x) != blocked_vertexes.end();
            }),
        matrix[u].end());*/
}

void Graph::make_min_graph(){
    vector<int> vertexes;
    for(auto i =0;i<matrix.size();i++){
        vertexes.push_back(i);
    }
    vector<int> rand_vertexes;
    for(int i = 0; i < matrix.size();i++){
        std::uniform_int_distribution<> r(0, vertexes.size()-1);
        int pos = r(gen);
        rand_vertexes.push_back(vertexes[pos]);
        vertexes.erase(vertexes.begin() + pos);
    }
    for(int i = 0; i < matrix.size()-1;i++){
        add_edge(rand_vertexes[i],rand_vertexes[i+1]);
    }

}

void Graph::generate(float p){
    make_min_graph();
    p = p / 2.0;
// 3. Задаем ПРАВИЛО ИГРЫ (распределение Бернулли).

    std::bernoulli_distribution d(p);
    for(int i = 0; i < matrix.size();i++){
        for (int  j = 0; j < matrix.size(); j++)
        {
            if(i == j) continue;
            if (d(gen)) add_edge(i,j);

        }

    }
}

int Graph::pull_random(){
    if (get_count_vertex() <= 2) return 1;
    //std::uniform_int_distribution<> r(0, matrix.size()-1);
    int size = matrix.size()-1;
    int u,v;
    int l_summ_dummy_rand = 0;
    while (1)
    {
        u = get_rand(0,size);
        v = get_rand(0,size);
        if(blocked_vertexes.find(u) == blocked_vertexes.end() && blocked_vertexes.find(v) == blocked_vertexes.end()
            && u!=v && is_connected(u,v)) break;
        l_summ_dummy_rand++;
    }
    /*int size_u = matrix[u].size()-1;
    while (1)
    {
        v = matrix[u][get_rand(0,size_u)];
        if(blocked_vertexes.find(v) == blocked_vertexes.end() && u != v) break;
        l_summ_dummy_rand++;
    }*/
    summ_dummy_rand += l_summ_dummy_rand;
    pull(u,v);
    return 0;
}

int Graph::run_Karger(){
    while (get_count_vertex() > 2)
    {
        pull_random();
    }

    return get_edges_count();
}

bool Graph::is_connected(int u, int v){
    for (int i =0; i < matrix[u].size();i++){
        if(matrix[u][i] == v) return true;
    }

    return false;
}

Graph* Graph::copy(){
    Graph* tmp = new Graph();
    tmp->matrix = matrix;
    tmp->blocked_vertexes = blocked_vertexes;
    return tmp;

}

void Graph::printMatrix(std::fstream& file){
    //cout<<"\n = = = MATRIX = = = \n";
    for(int i =0;i<matrix.size();i++){
        if(blocked_vertexes.find(i) != blocked_vertexes.end()){
        continue;
        }
        file<<i<<" | ";
        //cout<<i<<" | ";
        for(int j = 0;j<matrix[i].size();j++){

               // cout<<matrix[i][j]<<" ";
                file<<matrix[i][j]<<" ";

        }
        //cout<<"\n";
        file<<"\n";
    }
    //cout<<"\n = = = END = = = \n";
}

void Graph::printMatrix(){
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
