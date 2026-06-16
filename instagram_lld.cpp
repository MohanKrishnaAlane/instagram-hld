#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

class User;

class Post {
public:
    int post_id;
    User* author;
    std::string content;
    std::vector<User*> likes;
    std::vector<std::string> comments; // Simplified

    Post(int id, User* auth, const std::string& cont) : post_id(id), author(auth), content(cont) {}

    void like(User* user);
    void add_comment(const std::string& comment);
};

class User {
public:
    int user_id;
    std::string username;
    std::string email;
    std::vector<User*> followers;
    std::vector<User*> following;
    std::vector<Post*> posts;

    User(int id, const std::string& uname, const std::string& em) : user_id(id), username(uname), email(em) {}

    void follow(User* other);
    Post* post_content(const std::string& content);
};

void Post::like(User* user) {
    if (std::find(likes.begin(), likes.end(), user) == likes.end()) {
        likes.push_back(user);
    }
}

void Post::add_comment(const std::string& comment) {
    comments.push_back(comment);
}

void User::follow(User* other) {
    if (std::find(following.begin(), following.end(), other) == following.end()) {
        following.push_back(other);
        other->followers.push_back(this);
    }
}

Post* User::post_content(const std::string& content) {
    Post* post = new Post(posts.size() + 1, this, content);
    posts.push_back(post);
    return post;
}

class Feed {
public:
    User* user;

    Feed(User* u) : user(u) {}

    std::vector<Post*> get_feed() {
        std::vector<Post*> feed_posts;
        for (auto followed : user->following) {
            for (auto post : followed->posts) {
                if (feed_posts.size() < 10) { // Limit for demo
                    feed_posts.push_back(post);
                }
            }
        }
        // Sort by post_id descending (newest first)
        std::sort(feed_posts.begin(), feed_posts.end(), [](Post* a, Post* b) {
            return a->post_id > b->post_id;
        });
        return feed_posts;
    }
};

int main() {
    User user1(1, "alice", "alice@example.com");
    User user2(2, "bob", "bob@example.com");

    user1.follow(&user2);

    Post* post = user2.post_content("Hello Instagram from C++!");
    post->like(&user1);
    post->add_comment("Nice post!");

    Feed feed(&user1);
    auto my_feed = feed.get_feed();

    std::cout << "Feed for " << user1.username << ":\n";
    for (auto p : my_feed) {
        std::cout << "- " << p->content << " (by " << p->author->username << ")" << std::endl;
    }

    // TODO: Memory cleanup in real code
    return 0;
}