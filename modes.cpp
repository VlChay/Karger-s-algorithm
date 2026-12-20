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
#include "Graph.h"
#include "DSU.h"
#include "globals.h"
#include "modes.h"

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
    cout<<n;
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
            summ_dummy_rand = summ_dummy_rand + dsu.dummy_rand;

            int cur = best.load(std::memory_order_relaxed);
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

    auto now = std::chrono::steady_clock::now();
    double needtime = std::chrono::duration<double>(now - t_start).count();

    std::cout << "Итого: " << total << " прогонов, "
              << "лучший разрез = " << best.load()
              <<"\nв среднем "<< summ_dummy_rand / total <<" промахов в выборе вершины на проход "
              <<"("<<(float)(summ_dummy_rand / total)/n * 100.0 <<"%)"
              << "\n"
              <<RED<<"Затраченное время "<< needtime<<RESET<<"\n";

    return 0;
}

int test(){
    std::fstream inGraph(PATH,std::ios::in);
    Graph base(inGraph);

    DSU dsu(base.get_count_vertex(),base);
    cout<<dsu.new_process()<<'\n';
    return 0;
}

int DSU_singleCore(){
    std::fstream inGraph(PATH,std::ios::in);
     Graph base(inGraph);

    DSU dsu(base.get_count_vertex(),base);
    cout<<dsu.process()<<'\n';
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


int main_fastModel_withDSU_IMP() {
    std::fstream inGraph(PATH,std::ios::in);
    Graph base(inGraph);
    int n = base.get_count_vertex();
    cout<<n;
    float probability_correct = PROBABILITY_CORRECT;
    
    int total = 2.0 * std::log(n) * std::log(1.0/(1.0-probability_correct));
    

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
            int cut = dsu.new_process();
            summ_dummy_rand = summ_dummy_rand + dsu.dummy_rand;

            int cur = best.load(std::memory_order_relaxed);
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
    auto now = std::chrono::steady_clock::now();
    double needtime = std::chrono::duration<double>(now - t_start).count();

    std::cout << "Итого: " << total << " прогонов, "
              << "лучший разрез = " << best.load()
              <<"\nв среднем "<< summ_dummy_rand / total <<" промахов в выборе вершины на проход "
              <<"("<<(float)(summ_dummy_rand / total)/n * 100.0 <<"%)"
              << "\n"
              <<RED<<"Затраченное время "<< needtime<<RESET<<"\n";

    return 0;
}
