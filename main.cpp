#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <cmath>
using namespace std;

struct Student { int id; string name; double marks; };
string line(const string& prompt) {
    cout << prompt; string s; if (!getline(cin,s)) exit(0); return s;
}
template<class T> T number(const string& prompt, T low, T high) {
    while (true) { istringstream in(line(prompt)); T n; char extra;
        if (in >> n && !(in >> extra) && n >= low && n <= high) return n;
        cout << "Invalid input. Try again.\n";
    }
}
string nameInput() {
    while(true) { string s=line("Name: "); if(s.find_first_not_of(" \t")!=string::npos) return s; cout<<"Name cannot be empty.\n"; }
}
class Manager {
    vector<Student> records;
    auto findId(int id) { return find_if(records.begin(),records.end(),[id](const Student& s){return s.id==id;}); }
public:
    Manager() { ifstream in("students.txt"); Student s; while(in>>s.id>>quoted(s.name)>>s.marks) records.push_back(s); }
    void save() { ofstream out("students.txt"); for(const auto& s:records) out<<s.id<<' '<<quoted(s.name)<<' '<<setprecision(15)<<s.marks<<'\n'; out.close(); if(!out) cerr<<"Warning: could not save records.\n"; }
    void add() { int id=number<int>("ID: ",1,1000000000); if(findId(id)!=records.end()){cout<<"ID already exists.\n";return;} records.push_back({id,nameInput(),number<double>("Marks (0-100): ",0,100)}); save(); }
    // Grades use a simple project-defined scale.
    string grade(double m) { return m>=90?"A+":m>=80?"A":m>=70?"B":m>=60?"C":m>=50?"D":"F"; }
    void summary() { if(records.empty()){cout<<"No records.\n";return;} double total=0; int passed=0; for(const auto& s:records){total+=s.marks; if(s.marks>=50) ++passed;} cout<<"Students: "<<records.size()<<" | Average: "<<fixed<<setprecision(2)<<total/records.size()<<" | Passed: "<<passed<<" | Failed: "<<records.size()-passed<<'\n'; }
    void show(const Student& s) { cout<<s.id<<" | "<<s.name<<" | "<<fixed<<setprecision(2)<<s.marks<<" | Grade: "<<grade(s.marks)<<'\n'; }
    void view() { if(records.empty()) cout<<"No records.\n"; for(const auto& s:records) show(s); }
    void search() { auto it=findId(number<int>("ID: ",1,1000000000)); if(it==records.end()) cout<<"Not found.\n"; else show(*it); }
    void update() { auto it=findId(number<int>("ID: ",1,1000000000)); if(it==records.end()){cout<<"Not found.\n";return;} it->name=nameInput(); it->marks=number<double>("Marks (0-100): ",0,100); save(); }
    void remove() { auto it=findId(number<int>("ID: ",1,1000000000)); if(it==records.end()){cout<<"Not found.\n";return;} if(line("Delete record? (y/n): ")=="y"){records.erase(it);save();} }
};
int main(){ Manager m; while(true){ cout<<"\n=== Student Record Manager ===\n1. Add\n2. View\n3. Search\n4. Update\n5. Delete\n6. Performance summary\n0. Exit\n"; switch(number<int>("Choice: ",0,6)){case 1:m.add();break;case 2:m.view();break;case 3:m.search();break;case 4:m.update();break;case 5:m.remove();break;case 6:m.summary();break;case 0:return 0;} } }
