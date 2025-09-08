#include "iostream"
#include "fstream"
#include "vector"
#include "sstream"
#include "algorithm"
#include "string"
using namespace std;

class Person{
protected: string name;
    int year;
    string role;
    int group;
public: Person(const string& name, int year, const string& role, int group) : name(name), year(year), role(role), group(group){}
    virtual ~Person(){}
    virtual void print() const {
        cout << name << ", " <<  year << ", "<<  role  << group << endl;
    }
    const string& Role() const {
        return role;
    }
    int Year() const {
        return year;
    }

};
Person* Line(const string& line){
    stringstream ss(line);
    string surname, initials, role, groupword;
    int year, group;
    ss >> surname >> initials >> year;
    ss.ignore();
    ss >> role;
    ss.ignore();
    ss >> groupword >> group;
    string Name = surname + " " + initials;
    return new Person(Name, year, role, group);
}
int main(){
    ifstream file("legends.txt");
    vector <Person*> database;
    string line;
    while(getline(file, line)){
        Person* person = Line(line);
        if(person){
            database.push_back(person);
        }
    }
    file.close();
    cout << "Engineers: " << endl;
    for(const auto& p : database){
        if (p-> Role() == "enginner,"){
            p->print();
        }
    }
    vector<Person*> nopr;
    for(const auto& p: database){
        if(p->Role() != "predsedatel,"){
            nopr.push_back(p);
        }
    }
    sort(nopr.begin(), nopr.end(), [](Person* a, Person* b){
        return a->Year() < b->Year();
    });
    cout << "Ne predsedateli:" << endl;
    for (const auto& p : nopr) {
        p->print();
    }
    for(auto& p : database){
        delete p;
    }
}
