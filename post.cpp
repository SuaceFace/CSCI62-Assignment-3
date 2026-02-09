//
//  post.cpp
//  HW3
//
//  Created by David Dang on 1/31/26.
//

#include "post.h"

std::string Post::toString(){
    return message_ + " ("+ std::to_string(likes_) + " likes)";
}

std::string LinkPost::toString(){
    {return getMessage() + " (url: " + url_ + ") ("+ std::to_string(getLikes()) + " likes)";}
}
