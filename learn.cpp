#include <iostream>
#include <unistd.h>
using namespace std;
int main(int argc, char* argv[]) {
    int opt;
    while ((opt = getopt(argc, argv, "hn:")) != -1) {
        switch (opt) {
            case 'h' : cout << "Use -n to enter name"; break;
            case 'n' : cout  << "Entered Name is: " << optarg; break;
            default: cout << "Try Valid arguments"; break;
        }
    } 
    return 0;
}
