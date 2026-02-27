// Winter'24
// Instructor: Diba Mirza
// Student name: 
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <vector>
#include <cstring>
#include <algorithm>
#include <limits.h>
#include <iomanip>
#include <set>
#include <queue>
#include <sstream>
using namespace std;

#include "utilities.h"
#include "movies.h"

bool parseLine(string &line, string &movieName, double &movieRating);

int main(int argc, char** argv){
    if (argc < 2){
        cerr << "Not enough arguments provided (need at least 1 argument)." << endl;
        cerr << "Usage: " << argv[ 0 ] << " moviesFilename prefixFilename " << endl;
        exit(1);
    }

    ifstream movieFile (argv[1]);
 
    if (movieFile.fail()){
        cerr << "Could not open file " << argv[1];
        exit(1);
    }
   
  
    // Create an object of a STL data-structure to store all the movies
    Movies movieList;
    string line, movieName;
    double movieRating;
    // Read each file and store the name and rating
    while (getline (movieFile, line) && parseLine(line, movieName, movieRating)){
            movieList.push(movieName, movieRating);
    }

    movieFile.close();

    if (argc == 2){
            movieList.printList();
            return 0;
    }

    ifstream prefixFile (argv[2]);

    if (prefixFile.fail()) {
        cerr << "Could not open file " << argv[2];
        exit(1);
    }

    vector<string> prefixes;
    while (getline (prefixFile, line)) {
        if (!line.empty()) {
            prefixes.push_back(line);
        }
    }
    movieList.prefixSearch(prefixes);
    return 0;
}

/*Taking:
 - n as number of movies 
 - m as all prefixes in the array 
 - k as the average number of movies that start with each prefix
 - l as the average length of a movie title
 We must calculate time complexity. First, it interates through every prefix m. this means our final result is m*(something)
 Second,the O(n) for map.lower_bound() is log(n)
 for the third and final step, the sorting algorithm used to order the list is klog(k)
 Therefore, the time complexity is: O(m * (log(n) + k log(k)))
 For the space complexity, we start with a list of n movies of l length, so nl
 we store and delete an average of k movies every loop
 finally, we store a movie title for every prefix, so ml
 thus, the space complexity is O(nl+k+ml)
 I mainly designed my algorithm to minimize both time and space complexity as much as i could.
 The first thing I used was a minheap. However, the time complexity of part b was way too high with that data type.
 Then, I tried a Trie to sort movies by prefix, but printing out movies in rating order proved to be too space complex, so i scrapped that idea.
 Finally, I settled on a map for a perfect blend of time and space complexity. The map provided easier access to prefix sorting than minheap while being easier to sort by rating unlike the Trie.
 Low space complexity was definitely the harder part. The trie idea would have been very efficient for time, but sorting by rating would have taken way too much space.
*/

bool parseLine(string &line, string &movieName, double &movieRating) {
    int commaIndex = line.find_last_of(",");
    movieName = line.substr(0, commaIndex);
    movieRating = stod(line.substr(commaIndex+1));
    if (movieName[0] == '\"') {
        movieName = movieName.substr(1, movieName.length() - 2);
    }
    return true;
}