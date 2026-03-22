#ifndef STREAM_CPP
#define STREAM_CPP
#include <iostream>
#include "Sequence.cpp"
#include <sstream>
template <typename T>
class Stream{
private:
    Sequence<T> Seq;
public:
    Stream(const Sequence<T>& S):Seq(S){}
    static Stream<T> of(const Sequence<T>& s) { return Stream<T>(s); }
 
//функции:
Stream<T> Print_stream(){
    Seq.print();
    return Stream<T>(Seq);
}
Stream<T> Skip(int n){
    Sequence<T> res;
    for (int i=n; i<Seq.Size(); i++){
        res.Append(Seq[i]);
    }
    return Stream<T>(res);
}
Stream<T> Filter(bool (*bool_function) (T)){
    Sequence<T> res;
    for (int i=0; i<Seq.Size();i++){
        if (bool_function(Seq[i])==1){
            res.Append(Seq[i]);
        }
    }
    return Stream<T>(res);
}
Stream<T> Map(T (*function) (T)){
    Sequence<T> res;
    for (int i=0; i<Seq.Size();i++){
        res.Append(function(Seq[i]));

    }
    return Stream<T>(res);
}

int Find_First(bool (*bool_function) (T)){
    for (int i=0;i<Seq.Size(); i++){
        if (bool_function(Seq[i])){
            cout << i << endl;
            return i;
        }
    }
}
Stream<T> Sorted()
{
 int n = Seq.Size();
 if (n == 0) return Stream<T>(Seq);

 T minVal = Seq[0];
 T maxVal = Seq[0];
 for (int i = 1; i < n; i++) 
 {
  if (Seq[i] < minVal) minVal = Seq[i];
  if (Seq[i] > maxVal) maxVal = Seq[i];
 }

 int range = maxVal - minVal + 1;
 int* count = new int[range];
 for (int i = 0; i < range; i++) count[i] = 0;
 for (int i = 0; i < n; i++) count[Seq[i] - minVal]++;
 
 Sequence<T> res;
 for (int i = 0; i < range; i++) 
 {
  while (count[i] > 0) 
  {
   res.Append(i + minVal);
   count[i]--;
  }
 }

 delete[] count;
 return Stream<T>(res);
}
Stream<T> SortedTree()
{
 int n = Seq.Size();
 if (n == 0) return Stream<T>(Seq);

 T* val = new T[n];
 int* left = new int[n];
 int* right = new int[n];
 for (int i = 0; i < n; i++)
 {
  left[i] = -1;
  right[i] = -1;
 }

 int root = -1;
 int last = -1;

 for (int i = 0; i < n; i++)
 {
  T x = Seq[i];
  last++;
  val[last] = x;
  if (root == -1)
  {
   root = last;
   continue;
  }

  int cur = root;
  while (true)
  {
   if (x <= val[cur])
   {
    if (left[cur] == -1)
    {
     left[cur] = last;
     break;
    }
    cur = left[cur];
   }
   else
   {
    if (right[cur] == -1)
    {
     right[cur] = last;
     break;
    }
    cur = right[cur];
   }
  }
 }

 Sequence<T> res;
 inorder(root, val, left, right, res);

 delete[] val;
 delete[] left;
 delete[] right;

 return Stream<T>(res);
}
    string to_string() {
        stringstream ss;
        for (size_t i = 0; i < Seq.Size(); ++i) {
            ss << Seq[i] << " ";
        }
        return ss.str();
    }

private:
 void inorder(int idx, T* val, int* left, int* right, Sequence<T>& res)
 {
  if (idx == -1) return;
  inorder(left[idx], val, left, right, res);
  res.Append(val[idx]);
  inorder(right[idx], val, left, right, res);
 }


};