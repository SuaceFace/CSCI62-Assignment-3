//
//  network.h
//  CSCI62
//
//  Created by David Dang on 1/18/26.
//
#ifndef NETWORK_H
#define NETWORK_H
#include "user.h"
#include "post.h"
#include <iostream>

//Network contains User. It has a vector of User, and coordinates adding each other as friends, as well as adding new users.
//Network can read and write to files, given a cstring
class Network{
public:
    //default constructor
    //pre: none
    //post: creates a completely empty vector for users_
    Network(){
        users_ = {};
    }
    //destructor
    //pre: none
    //post: deletes all users, because they were made with pointers.
    ~Network(){
        for(int numUser = numUsers()-1; numUser >= 0; numUser--){
            delete users_[numUser];
        }
        for(int i = posts_.size()-1; i>= 0; i--){
            for(int j = posts_[i].size()-1; j>=0; j--){
                delete posts_[i][j];
            }
        }
    }
    //getter for a user
    //pre: none
    //post: returns nullptr if id is out of bounds, otherwise returns a user pointer
    User* getUser(int id);
    //setter for a user
    //pre: none
    //post: adds a user pointer to the vector
    void addUser(User* user);
    //creates a connection between 2 users
    //pre: none
    //post: if both names are found, and they aren't already friends, they are added to each others friendslist. Returns 0 if successful, -1 if not.
    int addConnection(std::string s1, std::string s2);
    //removes a connection between 2 users
    //pre: none
    //post: if both names are found, and they are already friends, they are removed from each others friendslist. Returns 0 if successful, -1 if not.
    int deleteConnection(std::string s1, std::string s2);
    //returns id of a user when provided a name
    //pre: name should be in "First Last" format
    //post: returns the id if found
    int getId(std::string name);
    //returns the number of Users in the Network.
    //pre: none
    //post: returns size of users_ vector, which is the same as # of users.
    int numUsers(){return users_.size();}
    //reads users from a filename into users_
    //pre: none
    //post: if valid filename, adds users to the users_ vector. Requires a specific format, otherwise breaks.
    void readUsers(const char* fname);
    //writes users from users_ into a file, given a filename
    //pre: none
    //post: if valid filename, outputs all users and their information as text
    void writeUsers(const char* fname);
    
    //compute the shortest relational distance between two users
    //pre:none
    //post: returns a vector of integers, indicating the path from "from" to "to". If from == to, returns a vector with just to. If no path found, empty vector.
    std::vector<int> shortestPath(int from, int to);
    //finds a user whose relational distance from the given user exactly matches the distance given
    //pre: none
    //post: returns a vector which is the path from "from" to "to". "to" also has an appropriate value passed by reference, if valid one found.
    std::vector<int> distanceUser(int from, int& to, int distance);
    //compute a list of from suggestions for a particular user
    //pre: none
    //post: returns a vector list of suggested friends. Score is the amount of mutuals that each of these suggested people share with "who"
    std::vector<int> suggestFriends(int who, int& score);
    //computes the connected components of the network
    //pre: none
    //post: returns a vector of vectors, which are disconnected groups
    std::vector<std::vector<int>> groups();
    //adds a post and inserts it
    //pre: none
    //post: takes post pointer, sets messageID, and pushes it to correct user's vector
    void addPost(Post* post);
    //gets a vector of post pointers for a provided user id
    //pre: none
    //post: returns all posts sent to a user based on their id.
    std::vector<Post*> getPosts(int id);
    //creates a string for a post and returns it
    //pre: getPostsString()
    //post: takes a post pointer, creates a string with the authors name, and calls post::toString(). then returns it.
    std::string postDisplayString(Post* post);
    //Returns a certain number of most recent posts for a user as a string
    //pre: none
    //post: takes a profile id and number of posts. calls postDisplayString() that many times, or all for all posts if howMany is too much. Combines and returns
    std::string getPostsString(int profileId, int howMany);
    //Reads post from file name
    //pre: none
    //post: Opens filename, then takes all information and makes posts out of it, and stores it in posts_.
    int readPosts(char* fname);
    //Post file output
    //pre: none
    //post: takes file name, and creates a new output file, writing all posts one by one to it, based on messageID.
    int writePosts(char* fname);
    //Helper functions
    int getNumPosts() {return numPosts_;}
    void setNumPosts(int num) {numPosts_ = num;}
    static bool sortPosts(Post* p1, Post* p2) {return p1->getMessageId() < p2->getMessageId();}
    
private:
    std::vector<User*> users_;
    std::vector<std::vector<Post*> > posts_;
    int numPosts_ = 0;
};
#endif
