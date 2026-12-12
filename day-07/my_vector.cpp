#include<iostream>
using namespace std;
class MyVector{
private:
    int* arr;int sz;int cap;
    void resize(){
        cap=2*cap;
        int* temp=new int[cap];
        for(int i=0;i<sz;i++){
            temp[i]=arr[i];
        }
        delete [] arr;
        arr=temp;

}
public:
        MyVector(){
        cap=1;sz=0;arr=new int[1];}
        ~MyVector(){
            delete [] arr;
        }
        MyVector(const MyVector& other){
            sz=other.sz;
            cap=other.cap;
            arr=new int[cap];
            for(int i=0;i<sz;i++){
                arr[i]=other.arr[i];
            }
        }
        MyVector& operator=(const MyVector& other){
                if(this==&other)return *this;
                delete[] arr;
                sz=other.sz;
                cap=other.cap;
                arr=new int[cap];
                for(int i=0;i<sz;i++){
                    arr[i]=other.arr[i];
                }
                return *this;
            }
        void push_back(int val){
            if(sz==cap){resize();}
            arr[sz]=val;
            sz++;
        }
        void pop_back(){
            if(sz>=1){
            sz--;}
        }
        int get(int idx) const {
            if(idx>=0 && idx<sz){
            return arr[idx];}
            else{ cout<<"out of bound"<<endl;return -1;}
        }
        int size() const {return sz;}
        int capacity() const {return cap;}

};

int main() {
    MyVector v;
    for (int i = 1; i <= 9; i++) {
        v.push_back(i * 10);
        cout << "pushed " << i * 10
             << " | size=" << v.size()
             << " | cap=" << v.capacity() << "\n";
    }
    v.pop_back();
    cout << "after pop, size=" << v.size() << ", last=" << v.get(v.size() - 1) << "\n";
    cout << "out of bounds test: " << v.get(99) << "\n";
    MyVector v2 = v;     // triggers Copy Constructor
v2.push_back(999);
cout << "v size=" << v.size() << " | v2 size=" << v2.size() << "\n";
return 0;
}
