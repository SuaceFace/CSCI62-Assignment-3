//
//  post.h
//  HW3
//
//  Created by David Dang on 1/31/26.
//
#ifndef POST_H
#define POST_H
#include<string>

class Post{
public:
    //default constructor
    //pre: none
    //post: creates an invalid post with default values.
    Post(){
        messageId_ = -1;
        profileId_ = 0;
        authorId_ = 0;
        message_ = "";
        likes_ = 0;
    }
    //parametrized constructor
    //pre: none
    //post: creates an post with given values, along with empty messageId
    Post(int pfId, int auId, std::string mess, int likes)
        : profileId_(pfId), authorId_(auId), message_(mess), likes_(likes){
        messageId_ = -1;
    }
    //virtual destructor
    //pre: none
    //post: empty but my old teacher said it's good practice to make one
    virtual ~Post(){}
    //messageId setter
    //pre: none
    //post: sets messageId_
    void setMessageId(int id)
        {messageId_ = id;}
    //getters
    //pre: none
    //post: gets relevant private variables
    int getMessageId()
        {return messageId_;}
    int getProfileId()
        {return profileId_;}
    int getAuthorId()
        {return authorId_;}
    std::string getMessage()
        {return message_;}
    int getLikes()
        {return likes_;}
    virtual std::string getURL() {return "";}
    //special string getter
    //pre: none
    //post: returns a stdstring with message and likes
    virtual std::string toString();
   
private:
    int messageId_;
        //id of the message. It should be set to -1 by default in both the default constructor and parameterized constructor.
    int profileId_;
        //id of the user who’s profile receives the post
    int authorId_;
        //id of the user who authors the post.
    std::string message_;
        //content of the post.
    int likes_;
        //number of users who have liked the post.
};

class LinkPost : public Post{
public:
    //default constructor
    //pre: none
    //post: creates an invalid post with default values, url empty
    LinkPost(){url_ = "";}
    //parametrized constructor
    //pre: none
    //post: creates an post with provided values. Parent constructor called by default, which sets profileID to -1
    LinkPost(int pfId, int auId, std::string mess, int likes, std::string url)
        : Post(pfId, auId, mess, likes), url_(url){}
    //url getter
    //pre: none
    //post: returns url
    std::string getURL() override
        {return url_;}
    //overridden toSTring
    //pre: none
    //post: returns a special stdstring with message, likes, and url
    std::string toString() override;
private:
    std::string url_;

};
#endif
    
