//
//  user.h
//  CSCI62
//
//  Created by David Dang on 1/5/26.
//
#ifndef USER_H
#define USER_H
#include <set>

//User is the most fundamental object in this project. It holds some values, but importantly has set<int> friends_, which is a list of other users it is friends with.
class User{
public:
    //default constructor
    //pre: none
    //post: creates a user with arbitrary values, and empty friendslist
    User(){
        id_ = -1;
        name_ = " ";
        year_ = -1;
        zip_ = -1;
        friends_ = {};
    }

    //inline constructor
    //pre: none
    //post: creates a user with the pass values, including the friendslist
    User(int i, std::string name, int year, int zip, std::set<int> friends) : id_(i), name_(name), year_(year), zip_(zip), friends_(friends){}
    
    //getters
    //pre: none
    //post: returns respective values of User
    int getId(){return id_;}
    std::string getName(){return name_;}
    int getYear(){return year_;}
    int getZip(){return zip_;}
    std::set<int>& getFriends(){return friends_;}
    
    //adds an id to the friendslist
    //pre: none
    //post: adds an id to the friendslist, if not friend already
    void addFriend(int id);
    //removes an id to the friendslist
    //pre: none
    //post: removes an id to the friendslist, if friends
    void deleteFriend(int id);
    
private:
    //id_ is usually index in the network
    //name_ is in "First Last" format
    //year_ is birthdate
    //friends_ is friendslist, holding ids. It is automatically sorted.
    int id_;
    std::string name_;
    int year_;
    int zip_;
    std::set<int> friends_;
};
#endif
