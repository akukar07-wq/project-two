#include <string>
#include <vector>
#include <set>
#include <map>
#include <iostream>
using namespace std;

class Movies
{
    private:
    map<string, double> movieList;
    
    public:
    Movies();
    void push(string title, double rating);
    void printList();
    void prefixSearch(const vector<string> &prefixes);
};