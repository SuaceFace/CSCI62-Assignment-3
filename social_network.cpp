//
//  social_network.cpp
//  CSCI62
//
//  Created by David Dang on 1/18/26.
//

#include "network.h"
#include <sstream>
using namespace std;

int main(int argc, char *argv[]){
    Network network;
    if(argc > 1) network.readUsers(argv[1]);
    if(argc > 2) network.readPosts(argv[2]);
    string option;
    int choice;
    bool loopFlag = true;
    while (loopFlag) {
        cout << "Enter an option (1 (add user), 2 (add friends), 3 (remove friends), 4(write to file), 5(print messages): " << endl;
        getline(cin, option);
        stringstream ss(option);
        ss >> choice;
        string fname, lname, name1, name2, filename;
        int id, year, zip, numPosts;
        const char* cstringName;
        switch(choice){
            case 1:
                //Input should be "1 First Last year zip"
                //no friends in friends lists, adds to the end of the users_ vector, thus giving them the highest id
                //Note, there is no way to remove users.
                id = network.numUsers()-1;
                ss >> fname >> lname >> year >> zip;
                name1 = fname + " " + lname;
                network.addUser(new User(id, name1, year, zip, set<int> {}));
                break;
            case 2:
                //Input should be "2 First Last First Last"
                //Adds a friendship if names were valid
                ss >> fname >> lname;
                name1 = fname + " " + lname;
                ss >> fname >> lname;
                name2 = fname + " " + lname;
                if(network.addConnection(name1, name2) == -1){
                    cout  << "Error, failed to find one of your users\n";
                }
                break;
            case 3:
                //Input should be "3 First Last First Last"
                //Removes a friendship if names were valid
                ss >> fname >> lname;
                name1 = fname + " " + lname;
                ss >> fname >> lname;
                name2 = fname + " " + lname;
                if(network.deleteConnection(name1, name2) == -1){
                    cout  << "Error, failed to find one of your users\n";
                }
                break;
            case 4:
                //Input should be "4 outputname.txt"
                //prints number of users to terminal
                ss >> filename;
                cstringName = filename.c_str();
                network.writeUsers(cstringName);
                cout << "Number of users written: " << network.numUsers() << endl;
                break;
            case 5:
                //Input should be "5 First Last numPosts
                //should show the 4 most recent posts on Aled Montes’s profile. You should show all Posts and LinkPosts. You should use the Network::getPostsString method, where the profileId is the id of the provided user.
                ss >> fname >> lname;
                name1 = fname + " " + lname;
                ss >> numPosts;
                id = network.getId(name1);
                cout << network.getPostsString(id, numPosts);
                break;
            default:
                //Any other input ends program
                loopFlag = false;
                break;
                
        }
    }
    return 0;
}
