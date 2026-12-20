#include <math.h>
#include <future>
#include <iostream>
#include <vector>
#include <memory>
#include <unordered_set>
#include <fstream>
#include <random>
#include <algorithm>
#include <string>
#include <sstream>
#include <atomic>
#include <chrono>
#include <thread>
#include <iomanip>
#include <set>
#include <string>
#define LOG 0
using std::cout,std::vector;

std::random_device rd; 
std::mt19937 gen(rd()); 

const char RED[] = "\033[1;31m";
const char GREEN[] = "\033[32m";
const char RESET[] = "\033[1;0m";
const char YELLOW[] = "\033[1;33m";

int get_rand(int min, int max){
    if (min > max) std::swap(min, max);
    static thread_local std::random_device rnd; 
    static thread_local std::mt19937 safety_gen(rnd()); 
    std::uniform_int_distribution<> dist(min, max);
    return dist(safety_gen);
}

class Graph{
    public:
    
    vector<vector<int>> matrix;
    std::unordered_set<size_t> blocked_vertexes;
    int summ_dummy_rand = 0;
    vector<vector<bool>> C;

    Graph(){};
    Graph(std::fstream& file){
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
            C[u][v] = true;
            C[v][u] = true;
            if (std::find(matrix[u].begin(), matrix[u].end(), v) == matrix[u].end()){
                add_edge(u, v);
            }
        }
    }
    ~Graph(){
       // cout<<"call terminate\n";
    };
    Graph(int start_size) : matrix(start_size){}
    Graph(int start_size,float p) : matrix(start_size){generate(p);}
    
   

    int rnd(int max = 0){ // USELESS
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
        return count / 2;
        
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
   
    void make_min_graph(){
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
   
    void generate(float p){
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
    

    int pull_random(){
        if (get_count_vertex() <= 2) return 1;
        //std::uniform_int_distribution<> r(0, matrix.size()-1);
        int size = matrix.size()-1;
        int u,v;
        int l_summ_dummy_rand = 0;
        while (1)
        {
            u = get_rand(0,size);
            v = get_rand(0,size);
            if(u!=v && blocked_vertexes.find(u) == blocked_vertexes.end() && blocked_vertexes.find(v) == blocked_vertexes.end()
                 && is_connected(u,v)) break;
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

    int run_Karger(){
        while (get_count_vertex() > 2)
        {
            pull_random();
        }
        
        return get_edges_count();
    }
    
    bool is_connected(int u, int v){
        for (int i =0; i < matrix[u].size();i++){
            if(matrix[u][i] == v) return true;
        }
        
        return false;
    }

    Graph* copy(){
        Graph* tmp = new Graph();
        tmp->matrix = matrix;
        tmp->blocked_vertexes = blocked_vertexes;
        return tmp;

    }
   
    void printMatrix(std::fstream& file){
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

struct DSU
{
    vector<int> DSU_size , parrent;
    Graph& base;
    int dummy_rand = 0;

    DSU(int n, Graph& gbase) : DSU_size(n+1), parrent(n+1),base(gbase){
        for(int i = 0;i < n;i++){
            parrent[i] = i;
        }
    }

    bool isConnected(int u, int v){
        return (getParrent(u) == getParrent(v));
    }

    int getParrent(int u){
        if (u == parrent[u]){
            return u;
        }
        return parrent[u] = getParrent(parrent[u]);
    }

    void connect(int u,int v){
        u = getParrent(u);  v = getParrent(v);
        if(u == v) return;

        if(DSU_size[u] < DSU_size[v])
            std::swap(u,v);
        
        DSU_size[u] += DSU_size[v];
        parrent[v] = parrent[u];

    }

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

    int process(){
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
};

#define streams 10
float PROBABILITY_CORRECT = 0.9;
std::string PATH = "tmp_graph"; 

int main_pullsModel(){ // pulls model
    std::fstream file1("gui/gui1",std::ios::out);
    std::fstream file2("gui/gui2",std::ios::out);
    std::fstream inGraph(PATH,std::ios::in);
    
    
    Graph y(inGraph);
    int n = y.get_count_vertex();
    float probability_correct = PROBABILITY_CORRECT;
    int launch_counts = (n*n / 2) * log(1.0 / (1.0 - probability_correct));
    cout<<"Для результата с вероятностью >= "<< probability_correct<<" нужно "
    << launch_counts<<" прогонов в "<<(launch_counts / streams)+1<<" запусках \n";
    cout<<"press enter for start or Ctrl+C for interapt ";
    std::cin.get();
    
    //Graph y(n,0.5);
    
    
    y.printMatrix();
    //y.printMatrix(file1);
    
    std::vector<std::future<int>> futures;
    std::vector<Graph*> copies;
        
        
    for (int i = 0; i < streams; ++i){
        Graph* g = y.copy();
        copies.push_back(g);
        futures.push_back(std::async(std::launch::async, &Graph::run_Karger,g));    
    }

    int done = 0;
    while (done < launch_counts)
    {
        for (auto& f : futures){
            if (f.wait_for(std::chrono::milliseconds(0)) == std::future_status::ready)
            ++done;

        }   
    }
    



    static int min_result_before = y.get_edges_count();
    for(int pool = 0; pool < (launch_counts / streams)+1; pool++){
        
        std::vector<std::future<int>> futures;
        std::vector<Graph*> copies;
        
        // запускаем все потоки
        for (int i = 0; i < streams; ++i){
            Graph* g = y.copy();
            copies.push_back(g);
            futures.push_back(std::async(std::launch::async, &Graph::run_Karger,g));
        }
    
    
        bool ready[streams] = {false};
        bool allready = true;
        short i =0;
    
        while (1)
        {   
            int done = 0;
            for (auto& f : futures){
                if (f.wait_for(std::chrono::milliseconds(0)) == std::future_status::ready)
                ++done;
            }
            //cout<<"Готово "<<done<<" из "<<streams<<"\n";
            if (done == futures.size()) { break; }

        }
    

    
        std::vector<int> results;
        results.push_back(min_result_before);
        for (auto& f : futures){
            results.push_back(f.get());
        }
        for (int r = 0; r < results.size(); r++){
            if(results[r] == 0){cout<<r<<" in pool "<<pool<<'\n';}
        }
        if(results.empty()){cout<<"empty res\n";}
        min_result_before = *(std::min_element(results.begin(),results.end()));
        int max_el = *(std::max_element(results.begin(),results.end()));
        for (int k = 0; k < streams; k++){
            delete copies[k];
        }

        cout<<"Пул "<<pool<<" завершил работу ["<<min_result_before<<' '<<max_el<<"] \n";
    }
    cout<<"Результат "<<min_result_before<<'\n';



    
    file1.close();
    file2.close();
             
    return 0;
}

int main_fastModel() {
    std::fstream inGraph(PATH,std::ios::in);
    Graph base(inGraph);
    int n = base.get_count_vertex();
    
    float probability_correct = PROBABILITY_CORRECT;
    int total = (n*n / 2) * std::log(1.0 / (1.0 - probability_correct));
    cout<<"Для результата с вероятностью >= "<< probability_correct<<" нужно "
    << total<<" прогонов в "<<(total / streams)+1<<" запусках \n";
    cout<<"press enter for start or Ctrl+C for interapt ";
    std::cin.get();

    std::atomic<int> best{base.get_edges_count()};
    std::atomic<int> next_task{0};
    std::atomic<int> done{0};                    // <-- счётчик выполненных
    std::atomic<double> summ_dummy_rand(0);

    const int nthreads = std::max(1u, std::thread::hardware_concurrency());
    cout<<"load therads: "<<nthreads<<'\n';
    auto worker = [&]() {
        //thread_local std::mt19937 rng(std::random_device{}());
        while (true) {
            int t = next_task.fetch_add(1, std::memory_order_relaxed);
            if (t >= total) break;

            Graph g = base;
            int cut = g.run_Karger();
            summ_dummy_rand = summ_dummy_rand + (double)g.summ_dummy_rand;
            int cur = best.load(std::memory_order_relaxed);
            //if(cur == 1){done = total;}
            while (cut < cur &&
                   !best.compare_exchange_weak(cur, cut, std::memory_order_relaxed)) {}

            done.fetch_add(1, std::memory_order_relaxed);   // <-- +1 задача
        }
    };

    std::vector<std::thread> threads;
    for (int i = 0; i < nthreads; ++i) threads.emplace_back(worker);

    // --- Печать прогресса из main, пока потоки работают ---
    auto t_start = std::chrono::steady_clock::now();
    int last_done = -1;
    while (done.load() < total) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        int d = done.load();
        if (d == last_done) continue;              // ничего не изменилось — не спамим
        last_done = d;

        auto now = std::chrono::steady_clock::now();
        double elapsed = std::chrono::duration<double>(now - t_start).count();
        double rate = d / elapsed;                  // задач/сек
        double eta  = rate > 0 ? (total - d) / rate : 0;

        std::cout <<YELLOW<< "\r" << d << "/" << total
                  << "  (" << std::fixed << std::setprecision(1)
                  << (100.0 * d / total) << "%)"
                  << "  rate=" << std::setprecision(0) << rate << "/s"
                  << "  ETA="  << std::setprecision(1) << eta << "s"
                  << "  best=" << best.load()
                  << "  avg miss rand =" << summ_dummy_rand / (d+1)
                  << "   ----<>"<<RESET
                  << std::flush;
    }
    std::cout << "\n";

    for (auto& th : threads) th.join();

    std::cout << "Итого: " << total << " прогонов, "
              << "лучший разрез = " << best.load() 
              <<"\nв среднем "<< summ_dummy_rand / total <<" промахов в выборе вершины на проход "
              <<"("<<(float)(summ_dummy_rand / total)/n * 100.0 <<"%)"
              << "\n";
              
    return 0;
}

int main_fastModel_withDSU() {
    std::fstream inGraph(PATH,std::ios::in);
    Graph base(inGraph);
    int n = base.get_count_vertex();
    
    float probability_correct = PROBABILITY_CORRECT;
    int total = (n*n / 2) * std::log(1.0 / (1.0 - probability_correct));
    cout<<"Для результата с вероятностью >= "<< probability_correct<<" нужно "
    << total<<" прогонов в "<<(total / streams)+1<<" запусках \n";
    cout<<"press enter for start or Ctrl+C for interapt ";
    std::cin.get();

    DSU dsu(base.get_count_vertex(),base);

    std::atomic<int> best{base.get_edges_count()};
    std::atomic<int> next_task{0};
    std::atomic<int> done{0};                    // <-- счётчик выполненных
    std::atomic<double> summ_dummy_rand(0);

    const int nthreads = std::max(1u, std::thread::hardware_concurrency());
    cout<<"load therads: "<<nthreads<<'\n';
    auto worker = [&]() {
        //thread_local std::mt19937 rng(std::random_device{}());
        while (true) {
            int t = next_task.fetch_add(1, std::memory_order_relaxed);
            if (t >= total) break;

            Graph g = base;
            DSU dsu(base.get_count_vertex(),base);
            int cut = dsu.process();
            summ_dummy_rand = summ_dummy_rand + (double)dsu.dummy_rand;

            int cur = best.load(std::memory_order_relaxed);
            //if(cur == 1){done = total;}
            while (cut < cur &&
                   !best.compare_exchange_weak(cur, cut, std::memory_order_relaxed)) {}

            done.fetch_add(1, std::memory_order_relaxed);   // <-- +1 задача
        }
    };

    std::vector<std::thread> threads;
    for (int i = 0; i < nthreads; ++i) threads.emplace_back(worker);

    // --- Печать прогресса из main, пока потоки работают ---
    auto t_start = std::chrono::steady_clock::now();
    int last_done = -1;
    while (done.load() < total) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        int d = done.load();
        if (d == last_done) continue;              // ничего не изменилось — не спамим
        last_done = d;

        auto now = std::chrono::steady_clock::now();
        double elapsed = std::chrono::duration<double>(now - t_start).count();
        double rate = d / elapsed;                  // задач/сек
        double eta  = rate > 0 ? (total - d) / rate : 0;

        std::cout <<YELLOW<< "\r" << d << "/" << total
                  << "  (" << std::fixed << std::setprecision(1)
                  << (100.0 * d / total) << "%)"
                  << "  rate =" << std::setprecision(0) << rate << "/s"
                  << "  ETA ="  << std::setprecision(1) << eta << "s"
                  << "  best =" << best.load()
                  << "  avg miss rand =" << summ_dummy_rand / (d+1)
                  <<"   ----<>"<<RESET                  
                  << std::flush;
    }
    std::cout << "\n";

    for (auto& th : threads) th.join();

    std::cout << "Итого: " << total << " прогонов, "
              << "лучший разрез = " << best.load() 
            <<"\nв среднем "<< summ_dummy_rand / total <<" промахов в выборе вершины на проход "
            <<"("<<(float)(summ_dummy_rand / total)/n * 100.0 <<"%)"
              << "\n";
              
    return 0;
}

int test(){
    std::fstream inGraph(PATH,std::ios::in);
     Graph base(inGraph);

    DSU dsu(base.get_count_vertex(),base);
    cout<<dsu.process()<<'\n';
    return 0;
}

int DSU_singleCore(){
    int n = 100;
    float p = 0.5;
    float probability_correct = PROBABILITY_CORRECT;
    int total = (n*n / 2) * std::log(1.0 / (1.0 - probability_correct));
    std::fstream inGraph("tmp_graph",std::ios::in);
     Graph base(inGraph);
    for(int i = 0; i < total;i++){
        DSU dsu(base.get_count_vertex(),base);
        dsu.process();
    }
    return 0;
}

int create_graph(int n, float p){
    std::fstream file("tmp_graph",std::ios::out);
    Graph graph(n,p);
    graph.printMatrix(file);
    return 0;
}

int main_compare(int count){
    std::fstream inGraph(PATH,std::ios::in);
    Graph base_classic(inGraph);
    DSU base_dsu(base_classic.get_count_vertex(),base_classic);
    cout<<"\nПрогон DSU на одном потоке\n";
    
    
    vector<DSU> vD;
    for(int i = 0;i < count; i++) {
        DSU tmp = base_dsu;
        vD.push_back(tmp);
    }
    
    auto t_start = std::chrono::steady_clock::now();
    int cut = base_classic.get_edges_count();
    for(int i = 0;i < count; i++) {
        
        cut =std::min(vD[i].process(),cut);
    }
    
    auto now = std::chrono::steady_clock::now();
    double elapsed_dsu = std::chrono::duration<double>(now - t_start).count();

    cout<<"dsu закончила работу\n";
    cout<<"\nПрогон классики на одном потоке\n";
    
    vector<Graph> vG;
    for(int i = 0;i < count; i++) {
        Graph tmp = base_classic;
        vG.push_back(tmp);
    }
    
    t_start = std::chrono::steady_clock::now();
    cut = base_classic.get_edges_count();
    for(int i = 0;i < count; i++) {
        
        cut =std::min(vG[i].run_Karger(),cut);
    }
    now = std::chrono::steady_clock::now();
    
    double elapsed_classic = std::chrono::duration<double>(now - t_start).count();

    cout<<"DSU выполнила прогон на "<<count<<" запусков за "<< elapsed_dsu<<"c\n"
        <<"Классическая реализация выполнила прогон на "<<count<<" запусков за "<< elapsed_classic<<"c\n";
    
    if(elapsed_classic >= elapsed_dsu) cout<<"Классическая реализация медленнее на "<<((float)elapsed_classic/elapsed_dsu - 1.0)*100.0<<"%\n";
    else cout<<"DSU медленнее на "<<((float)elapsed_dsu/elapsed_classic - 1.0)*100.0<<"%\n";
    return 0;
}   

int main(){

    
    int choice = -1;
    while (1)
    {   
        cout<<"\nТекущая вероятность "<<PROBABILITY_CORRECT<<'\n'
            <<"Текущий файл "<<PATH<<"\n\n";
        
        cout<<"Выберите схему запуска:"
            <<RED<<"\n\t0) ВЫХОД"<<RESET
            <<"\n\t1) Сравнение классики и dsu"
            <<"\n\t2) true-multithreading"
            <<"\n\t3) DSU"
            <<"\n\t4) test"
            <<"\n\t5) Характеристики графа"
            <<"\n\t8) Создать граф"
            <<"\n\t9) Изменить вероятность"
            <<"\n\t10) Изменить входной файл графа\n";
        std::cin>>choice;
        cout<<GREEN<<"\n- - -v- - -    Выходные данные    - - -v- - - \n"<<RESET;
    
    std::fstream t(PATH,std::ios::in);
    Graph gt(t);
    int count = 0;
    switch (choice)
    {
    case 1:
        cout<<"Введите кол-во прогонов для замера (замер производится на 1 поток):\n";
        std::cin>>count;
        main_compare(count);
        break;
    
    case 2:
        main_fastModel();
        break;
    case 3:
        main_fastModel_withDSU();
        break;
    case 4:
        //DSU_singleCore();
        test();
        break;
    case 5:
        cout<<"\nКол-во вершин: "<<gt.get_count_vertex()
            <<"\nКол-во рёбер: "<<gt.get_edges_count()
            <<"\nСредняя плотность: "<<(float)gt.get_edges_count()/(gt.get_count_vertex()*(gt.get_count_vertex()-1.0))
            <<'\n';
        break;
    
    case 8:{

        int n_l = 0;
        float p_l = 0.0;
        cout<<"Введите кол-во вершин графа: \n";
        std::cin>>n_l;
        cout<<"Введите вероятность появления ребра: \n";
        std::cin>>p_l;
        if(p_l > 1.0) p_l = 1.0;
        create_graph(n_l,p_l);
        break;}
    case 9:
        cout<<"Введите вероятность с которой хотите найти минимальный разрез в формате(0.ddd)\n";
        std::cin>>PROBABILITY_CORRECT;
        if(PROBABILITY_CORRECT > 1.0) PROBABILITY_CORRECT = 1.0;
        break;
    case 10:
        cout<<"Введите пусть к файлу графа (по умолчанию 'tmp_graph')"
        <<"\n(Граф должен быть связыным, отдельной проверки этого нет):\n";
        std::cin>>PATH;
        break;
    case 0:
        return 0;
    default:
        cout<<"\nНеверный ввод\n";
        break;
    }
        cout<<GREEN<<"\n- - -^- - - Конец выходных данных - - -^- - - \n"<<RESET;
    }
    return 0;
}