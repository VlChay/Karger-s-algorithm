#ifndef GRAPH_H
#define GRAPH_H

#include <math.h>
#include <iostream>
#include <vector>
#include <unordered_set>
#include <fstream>
#include <random>
#include <algorithm>
#include <string>
#include <sstream>

using std::cout,std::vector;

class Graph{
    public:

    vector<vector<int>> matrix;
    std::unordered_set<size_t> blocked_vertexes;
    int summ_dummy_rand = 0;
    vector<vector<bool>> C;

    Graph(){};
    Graph(std::fstream& file);
    ~Graph(){
       // cout<<"call terminate\n";
    };
    Graph(int start_size) : matrix(start_size){}
    Graph(int start_size,float p) : matrix(start_size){generate(p);}

    int rnd(int max = 0); // USELESS

    int get_count_vertex();
    int get_edges_count(); //for all Graph
    int get_edges_count(int u); // for vertex
    void add_vertex();
    void add_edge(int u, int v);
    void erase_vertex(int u);
    void check_loop(int u);
    void pull(int u, int v);
    void make_min_graph();
    void generate(float p);
    int pull_random();
    int run_Karger();
    bool is_connected(int u, int v);
    Graph* copy();
    void printMatrix(std::fstream& file);
    void printMatrix();
};

#endif
