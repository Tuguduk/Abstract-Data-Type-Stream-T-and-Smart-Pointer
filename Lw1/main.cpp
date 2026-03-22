#include<iostream>
#include "stream.cpp"

using namespace std;
bool two(int n) { return n > 2; }
bool six(int n) { return n > 6; }
bool even(int n) { return n % 2 == 0; }


int main(){
    //cout << two(1);
    // cout << prib_2(5);

    int jj[5] = {1, 3, 10, 4, 5};
    Sequence<int> p;
    p.add(2);
    //p.print();

    Sequence<int> pp(jj, 5);
    //pp.print();
    //std::cout<<"lkjhg";
    Sequence<int> pp1(pp);
    //pp1.print();

    pp1.pop(1);
    //pp1.print();

    // auto s = Stream<int>::of(pp); 
    Stream<int> s = Stream<int>::of(pp);
    //s.Print_stream().Skip(1).Print_stream().Filter(*two).Print_stream().Map(*prib_2).Print_stream().SortedTree().Print_stream();
    return 0;

}
//красивый интерфейс(текстовый), протестить большой объем данных для дерева(время работы в эксель), работа с файлом(запись в файл)
