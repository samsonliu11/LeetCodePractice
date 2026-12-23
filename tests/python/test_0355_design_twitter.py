import unittest

from helpers import load_solution, rng, timed

module = load_solution("0355-design-twitter.py")


class DesignTwitterTest(unittest.TestCase):
    def test_example(self):
        twitter = module.Twitter()
        twitter.postTweet(1, 5)
        self.assertEqual(twitter.getNewsFeed(1), [5])
        twitter.follow(1, 2)
        twitter.postTweet(2, 6)
        self.assertEqual(twitter.getNewsFeed(1), [6, 5])
        twitter.unfollow(1, 2)
        self.assertEqual(twitter.getNewsFeed(1), [5])

    def test_empty_state(self):
        twitter = module.Twitter()
        self.assertEqual(twitter.getNewsFeed(3), [])
        twitter.unfollow(3, 4)
        twitter.follow(3, 4)
        self.assertEqual(twitter.getNewsFeed(3), [])

    def test_random_traces(self):
        random = rng()
        for _ in range(200):
            twitter, posts, follows = module.Twitter(), [], set()
            for tweet in range(150):
                user, other = random.sample(range(1, 6), 2)
                action = random.randrange(4)
                if action == 0:
                    twitter.follow(user, other)
                    follows.add((user, other))
                elif action == 1:
                    twitter.unfollow(user, other)
                    follows.discard((user, other))
                else:
                    twitter.postTweet(user, tweet)
                    posts.append((user, tweet))
                feed = [t for author, t in reversed(posts) if author == user or (user, author) in follows]
                self.assertEqual(twitter.getNewsFeed(user), feed[:10])

    def test_large(self):
        def run():
            twitter = module.Twitter()
            for user in range(2, 501):
                twitter.follow(1, user)
            for tweet in range(10001):
                twitter.postTweet(tweet % 500 + 1, tweet)
            for _ in range(15000):
                feed = twitter.getNewsFeed(1)
            return feed
        feed, seconds = timed(run)
        self.assertEqual(feed, list(range(10000, 9990, -1)))
        self.assertLess(seconds, 10)


if __name__ == "__main__":
    unittest.main()
