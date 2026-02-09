//
//  network.cpp
//  CSCI62
//
//  Created by David Dang on 1/18/26.
//
#include "network.h"
#include <fstream>
#include <sstream>
#include <iostream>

//takes in an ID and returns a pointer to the corresponding User. If there is no user with that id, return a nullptr.
User* Network::getUser(int id){
    if(id < 0 || id >= numUsers()) return nullptr;
    else return users_[id];
}

//add a User to the Network database. This method should accept a pointer to a User object.
void Network::addUser(User* user){
    if((std::find(users_.begin(), users_.end(), user) == users_.end())){
        users_.push_back(user);
        posts_.push_back(std::vector<Post*> {});
    }
}

//takes two strings each in the [firstname] [lastname] format, the names of two users, and adds a friend connection if it doesn’t exist. Return -1 if either user is invalid and 0 otherwise.
int Network::addConnection(std::string s1, std::string s2){
    int validFlag = -1;
    //check if they tried to connect one person to themself
    if(s1 == s2) return validFlag;
    //search vector for user 1. Then search for user 2. Then connect them. Set flag as valid.
    for(User* user1 : users_){
        if(user1->getName() == s1){
            for(User* user2 : users_){
                if(user2->getName() == s2){
                    user1->addFriend(user2->getId());
                    user2->addFriend(user1->getId());
                    validFlag = 0;
                }
            }
        }
    }
    return validFlag;
}

//takes two strings each in the [firstname] [lastname] format, the names of two users, and delete the friend connection if it exists. Return -1 if either user is invalid and 0 otherwise.
int Network::deleteConnection(std::string s1, std::string s2){
    int validFlag = -1;
    //check if they tried to disconnect one person from themself
    if(s1 == s2) return validFlag;
    //search vector for user 1. Then search for user 2. Then connect them. Set flag as valid.
    for(User* user1 : users_){
        if(user1->getName() == s1){
            for(User* user2 : users_){
                if(user2->getName() == s2){
                    user1->deleteFriend(user2->getId());
                    user2->deleteFriend(user1->getId());
                    validFlag = 0;
                }
            }
        }
    }
    return validFlag;
}

//take a string in the [firstname] [lastname] format and return the id for that user, or -1 if no user exists.
int Network::getId(std::string name){
    int id = -1;
    for(User* user : users_){
        if(user->getName() == name){
            id = user->getId();
        }
    }
    return id;
}
//initializes all of the network’s information from a file. This method takes the file name as a char* (c string).
void Network::readUsers(const char* fname){
    std::ifstream fin(fname);
    if(!fin){
        std::cout << "Error opening the input file: \""<< fname << "\"" << std::endl;
        exit(EXIT_FAILURE);
    }
    int numUsers;
    fin >> numUsers;
    std::string line;
    for(int i = 0; i < numUsers; i++){
        int id, year, zip, connection;
        std::string name;
        std::set<int> friends;
        fin >> id;
        getline(fin >> std::ws, name);
        fin >> year >> zip;
        fin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        getline(fin, line);
        if(!line.empty()){
            std::stringstream ss(line);
            while (ss >> connection) friends.insert(connection);
        }
        
        users_.push_back(new User(id, name, year, zip, friends));
        posts_.push_back(std::vector<Post*> {});
    }
}

//that writes all of the network’s information to a file. This method takes the file name as a char* (c string).
void Network::writeUsers(const char* fname){
    std::ofstream myFile(fname);
    if (myFile.is_open()) {
        myFile << numUsers() << "\n";
        for(int i = 0; i < numUsers(); i++){
            myFile << i << "\n";
            myFile << "\t" << users_[i]->getName() << "\n";
            myFile << "\t" << users_[i]->getYear() << "\n";
            myFile << "\t" << users_[i]->getZip() << "\n";
            myFile << "\t";
            std::set<int> friends = users_[i]->getFriends();
            for(int currFriend : friends){
                myFile << currFriend << " ";
            }
            myFile << "\n";
        }
        myFile.close();
    }
}


//compute the shortest relational distance between two users (minimum number of edges between two users/vertices). It should return a vector containing a shortest path of vertices starting at User from and ending at user to. You may add other private helper functions to your network class.
std::vector<int> Network::shortestPath(int from, int to){
    std::queue<int> q;
    std::vector<bool> visited(numUsers(), 0);
    std::vector<int> prev(numUsers(), -1);
    std::vector<int> shortest;
    if(from == to){
        shortest.push_back(from);
        return shortest; //Early return if from and to are the same node
    }
    visited[from] = true;
    q.push(from);
    while(q.size() > 0){
        int cur = q.front();
        q.pop();
        std::set<int> curFriendsList = getUser(cur)->getFriends();
        for(int neighbor : curFriendsList){
            if(!visited[neighbor]){
                prev[neighbor] = cur;
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    int cur = to;
    if(prev[to] != -1){ //Catches the case where to is not connected to from
        while(cur != -1){
            shortest.push_back(cur);
            cur = prev[cur];
        }
        reverse(shortest.begin(), shortest.end());
    }
    return shortest;
}

//finds a user whose relational distance from the given user exactly matches the distance given, and returns the shortest path to that user. The call by reference parameter int & to should be set to the id of the user found, and the method should return a vector of the IDs of the users on the shortest path. If no such user exists, the function should return an empty vector and set the ”to” parameter to -1.
std::vector<int> Network::distanceUser(int from, int& to, int distance){
    std::queue<int> q;
    std::vector<bool> visited(numUsers(), 0);
    std::vector<int> prev(numUsers(), -1);
    std::vector<int> dist(numUsers(), -1);
    visited[from] = true;
    dist[from] = 0;
    q.push(from);
    while(q.size() > 0){
        int cur = q.front();
        q.pop();
        std::set<int> curFriendsList = getUser(cur)->getFriends();
        for(int neighbor : curFriendsList){
            if(!visited[neighbor]){
                prev[neighbor] = cur;
                visited[neighbor] = true;
                dist[neighbor] = dist[cur]+1;
                q.push(neighbor);
            }
        }
    }
    std::vector<int> shortest;
    for(int i = 0; i < numUsers(); i++){
        if(dist[i] == distance){ //if we find a user of correct distance, record the route, set reference as the found userId, and exit loop
            int cur = i;
            while(cur != -1){
                shortest.push_back(cur);
                cur = prev[cur];
            }
            to = i;
            reverse(shortest.begin(), shortest.end());
            break;
        }
        else{ //Keep setting reference variable to -1 until someone of correct distance is found.
            to = -1;
        }
    }
    return shortest;
}
//compute a list of from suggestions for a particular user who. You should suggest users who have a ’strong’ connection to the friends of the specified user. To do so, say that the “score” of a potential new friend is the number of common friends they would share with the specified user. Return a list of friend suggestions corresponding to the users with the highest score. Obviously, you should not consider any users who are already friends. Set the call by reference parameter score to the highest score found, and return a list of the ids of Users who have that score. If no suggestions exists, return the empty vector and set score to 0.
std::vector<int> Network::suggestFriends(int who, int& score){
    //If we share a friend, the shortest distance should be 2
    
    std::queue<int> q;
    std::vector<bool> visited(numUsers(), 0);
    std::vector<int> prev(numUsers(), -1);
    std::vector<int> dist(numUsers(), -1);
    std::vector<int> scores(numUsers(), 0); //Scores tracks the number of shared mutuals that each user has to who.
    visited[who] = true;
    dist[who] = 0;
    q.push(who);
    while(q.size() > 0){
        int cur = q.front();
        q.pop();
        std::set<int> curFriendsList = getUser(cur)->getFriends();
        for(int neighbor : curFriendsList){
            if(!visited[neighbor]){
                prev[neighbor] = cur;
                visited[neighbor] = true;
                dist[neighbor] = dist[cur]+1;
                q.push(neighbor);
                
                if(dist[neighbor] == 2) scores[neighbor] = 1;
            }
            else if(visited[neighbor] && dist[cur] == 1 && dist[neighbor] == 2){
                scores[neighbor]+=1;
            }
        }
    }
    std::vector<int> highScores;
    score = 0;
    for(int i = 0; i < scores.size(); i++){
        if(scores[i] > score){
            score = scores[i];
            highScores.clear();
            highScores.push_back(i);
        }
        else if(scores[i] == score){
            highScores.push_back(i);
        }
    }
    if(score == 0){
        score = -1; //Means no mutuals found, set to -1
        highScores.clear();
    }
    return highScores; //returns empty if no mutuals found. Otherwise returns a vector of everyone who has the maximum mutuals found
}

//computes the connected components of the network. A connected component is a group of users who all have paths to one another but have no edges to all other uses. You must use DFS to compute the connected components of the network. The output should be a list of lists, where each list contains the ids of the users in one connected component.
std::vector<std::vector<int>> Network::groups(){
    std::vector<std::vector<int>> allGroups;
    std::stack<int> stck; //DFS uses stacks
    std::vector<bool> visited(numUsers(), 0);
    
    while(std::count(visited.begin(),visited.end(), 0) > 0){ //Keep going until you run out of unvisited Users
        std::vector<int> curGroup;
        auto start = std::find(visited.begin(), visited.end(), 0);
        int beginIndex = start - visited.begin(); //Index of first unvisited value
        visited[beginIndex] = true;
        stck.push(beginIndex);
        curGroup.push_back(beginIndex);
        while(stck.size() > 0){
            int cur = stck.top();
            stck.pop();
            std::set<int> curFriendsList = getUser(cur)->getFriends();
            for(int neighbor : curFriendsList){
                if(!visited[neighbor]){
                    visited[neighbor] = true;
                    stck.push(neighbor);
                    curGroup.push_back(neighbor); //Add this neighbor to the group.
                }
            }
        }
        //Add this group to the vector of groups
        allGroups.push_back(curGroup);
    }
    return allGroups;
}

//adds a post with the provided parameters. Note that when a post object is created, its message id is not set. This addPost method should assign the messageId. You may assume that the existing messages are numbered 0,1,2,3,..., and assign the next number as the messageId to the new post.
void Network::addPost(Post* post){
    int postUser = post->getProfileId();
    int messageId = getNumPosts();
    
    setNumPosts(getNumPosts() + 1);
    post->setMessageId(messageId);
    
    posts_[postUser].push_back(post);
}

//returns the posts for user with id id.
std::vector<Post*> Network::getPosts(int id){
    return posts_[id];
}

//returns a string “[author name] wrote: [toString]”, where [author name] is the name of the post’s author, and [toString] is the result of calling the Post’s toString function.
std::string Network::postDisplayString(Post* post){
    int authorId = post->getAuthorId();
    std::string authorName = users_[authorId]->getName();
    return authorName + " wrote: " + post->toString();
}

//returns a string that holds the most recent howMany posts for user profileId (or all posts, if there are less than howMany),
std::string Network::getPostsString(int profileId, int howMany){
    std::string output;
    int minJ = (posts_[profileId].size()-1) - howMany;
    
    if(minJ < 0) minJ = 0;
    for(int j = posts_[profileId].size()-1; j >= minJ; j--){
        output += postDisplayString(posts_[profileId][j]) + "\n\n";
        //return string will consist of the concatenation of the correct number of Posts’ strings, where the individual Post strings are separated by two newline characters.
    }
    return output;
}

//should read the posts from a file. Note the mixture of Posts and LinkPosts in the file.
int Network::readPosts(char* fname){
    std::ifstream fin(fname);
    int numPosts;

    if(!fin){
        std::cout << "Error opening the input file: \""<< fname << "\"" << std::endl;
        return -1;
    }
    fin >> numPosts;
    setNumPosts(numPosts);
    posts_.reserve(numUsers());
    for(int i = 0; i < getNumPosts(); i++){
        int messageId, profileId, authorId, likes;
        std::string messageText, url;
        
        fin >> messageId;
        getline(fin >> std::ws, messageText);
        fin >> profileId >> authorId >> likes;
        fin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        getline(fin, url);
        if(!url.empty()){
            url.erase(0, 1);
            LinkPost* newLPost = new LinkPost(profileId, authorId, messageText, likes, url);
            newLPost->setMessageId(messageId);
            posts_[profileId].push_back(newLPost);
        }
        else{
            Post* newPost = new Post(profileId, authorId, messageText, likes);
            newPost->setMessageId(messageId);
            posts_[profileId].push_back(newPost);
        }
    }
    return 0;
}

//should write the posts to a file. Note the mixture of Posts and LinkPosts in the file.
int Network::writePosts(char* fname){
    std::ofstream fou(fname);
    std::vector<Post*> allPosts;

    if(!fou){
        std::cout << "Error opening the output file: \""<< fname << "\"" << std::endl;
        return -1;
    }
    for(int i = 0; i<posts_.size(); i++){
        for(int j = 0; j < posts_[i].size(); j++){
            allPosts.push_back(posts_[i][j]);
        }
    }
    sort(allPosts.begin(), allPosts.end(), Network::sortPosts);
    
    fou << getNumPosts() << "\n";
    for(int i = 0; i < getNumPosts(); i++){
        fou << i << "\n";
        fou << "\t" << allPosts[i]->getMessage() << "\n";
        fou << "\t" << allPosts[i]->getProfileId() << "\n";
        fou << "\t" << allPosts[i]->getAuthorId() << "\n";
        fou << "\t" << allPosts[i]->getLikes() << "\n";
            fou << "\t" << allPosts[i]->getURL() << "\n";
    }
    fou.close();
    return 0;
}
