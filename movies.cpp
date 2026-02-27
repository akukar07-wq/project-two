#include "movies.h"
#include <iterator>


Movies::Movies()
{

}
void Movies::push(string title, double rating)
{
    movieList[title] = rating;
}
void Movies::printList()
{
   for(auto it : movieList)
   {
    cout<<it.first<< ", "<<it.second<<endl;
   }
}
void Movies::prefixSearch(const vector<string> &prefixes)
{
    vector<string> finalStatements;
    for(const string &prefix : prefixes)
    {
        auto it = movieList.lower_bound(prefix);
            vector<pair<string,double>> matches;
            while(it != movieList.end() && it->first.substr(0, prefix.size()) == prefix) {
                matches.push_back(*it);
                ++it;
            }
            if(matches.empty()) {
                cout << "No movies found with prefix " << prefix << endl;
                continue;
            }
            sort(matches.begin(), matches.end(), [](const auto &a, const auto &b) {
                if(a.second == b.second)
                {
                    return a.first<b.first;
                }
                return a.second > b.second;
            });
            for(const auto &p : matches) {
                cout << p.first << ", " << p.second << endl;
            }
            cout<<endl;
            string doubleToString = to_string(matches[0].second).substr(0, 3);
            if(matches[0].second == 10)
            {
                doubleToString = "10";
            }
            finalStatements.push_back("Best movie with prefix "+prefix+" is: "+matches[0].first+" with rating " +doubleToString);
    }
    for(string statement:finalStatements)
    {
        cout<<statement<<endl;
    }

}

