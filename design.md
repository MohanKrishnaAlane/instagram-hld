# Instagram Low-Level Design (LLD)

## Core Classes

### 1. User
- Attributes: user_id, username, email, followers[], following[], posts[]
- Methods: follow(), post_content()

### 2. Post
- Attributes: post_id, author, content, likes[], comments[]
- Methods: like(), comment()

### 3. Comment
- Attributes: comment_id, author, text

### 4. Feed
- Generates personalized feed based on following users

## Key Features Covered
- User authentication (simplified)
- Follow/Unfollow
- Post creation
- Like/Comment on posts
- Feed generation

## Design Principles
- OOP: Encapsulation, Inheritance (extendable)
- Scalability: In real-world, use databases (PostgreSQL for relational, Cassandra for feeds)
- Caching: Redis for hot feeds

Extend this for stories, reels, DMs, etc.