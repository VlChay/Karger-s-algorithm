#include <iostream>
int counter = 0;
  

int main(){


    int in = 0;
    std::cin>>in;
    while (1)
    {
        if(in <= 2.0){break;}
        in = in/1.4;
        std::cout<<in<<"\n";
        counter++;
    }
    std::cout<<" - "<<counter<<"\n";
    return 0;
}