//
//  user.cpp
//  CSCI62
//
//  Created by David Dang on 1/5/26.
//

#include "user.h"

void User::addFriend(int id){
    //friend not found -> add
    if((friends_.find(id) == friends_.end())){
        friends_.insert(id);
    }
}
void User::deleteFriend(int id){
    //friend found -> erase
    if((friends_.find(id) != friends_.end())){
        friends_.erase(id);
    }
}
