#include <iostream>
#include <fstream>
#include "Graph.h"
#include "globals.h"
#include "modes.h"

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
            <<"\n\t6) Улучшенная DSU"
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
            <<"\nКол-во рёбер: "<<gt.get_edges_count()<<"\n";
        break;
    case 6:
        main_fastModel_withDSU_IMP();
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
