# Instagram LLD in Python

class User:
    def __init__(self, user_id, username, email):
        self.user_id = user_id
        self.username = username
        self.email = email
        self.followers = []
        self.following = []
        self.posts = []

    def follow(self, other_user):
        if other_user not in self.following:
            self.following.append(other_user)
            other_user.followers.append(self)

    def post_content(self, content):
        post = Post(len(self.posts) + 1, self, content)
        self.posts.append(post)
        return post

class Post:
    def __init__(self, post_id, author, content):
        self.post_id = post_id
        self.author = author
        self.content = content
        self.likes = []
        self.comments = []

    def like(self, user):
        if user not in self.likes:
            self.likes.append(user)

    def comment(self, user, comment_text):
        comment = Comment(len(self.comments) + 1, user, comment_text)
        self.comments.append(comment)
        return comment

class Comment:
    def __init__(self, comment_id, author, text):
        self.comment_id = comment_id
        self.author = author
        self.text = text

class Feed:
    def __init__(self, user):
        self.user = user

    def get_feed(self):
        feed_posts = []
        for followed in self.user.following:
            feed_posts.extend(followed.posts[-5:])  # last 5 posts
        # Sort by recency or other criteria
        return sorted(feed_posts, key=lambda p: p.post_id, reverse=True)

# Example usage
if __name__ == "__main__":
    user1 = User(1, "alice", "alice@example.com")
    user2 = User(2, "bob", "bob@example.com")
    user1.follow(user2)
    post = user2.post_content("Hello Instagram!")
    post.like(user1)
    print(f"Feed for {user1.username}: {[p.content for p in Feed(user1).get_feed()]}")