# Time: O(u) per getNewsFeed for u users with tweets, O(1) expected otherwise
# Space: O(users + follows)
# Topic: Hash Table, Heap
from collections import defaultdict, deque
from heapq import nlargest
from itertools import chain, islice


class Twitter:
    FEED_SIZE = 10

    def __init__(self):
        self.clock = 0
        # Each author's ten newest tweets, with authors ordered by their latest tweet.
        self.tweets = {}
        self.following = defaultdict(set)

    def postTweet(self, userId: int, tweetId: int) -> None:
        self.clock += 1
        timeline = self.tweets.pop(userId, None) or deque(maxlen=self.FEED_SIZE)
        timeline.append((self.clock, tweetId))
        self.tweets[userId] = timeline

    def getNewsFeed(self, userId: int) -> list[int]:
        followed = self.following[userId]
        timelines = (
            timeline
            for author, timeline in reversed(self.tweets.items())
            if author == userId or author in followed
        )
        # Only the ten most recently active authors can appear in the feed.
        latest = chain.from_iterable(islice(timelines, self.FEED_SIZE))
        return [tweet for _, tweet in nlargest(self.FEED_SIZE, latest)]

    def follow(self, followerId: int, followeeId: int) -> None:
        self.following[followerId].add(followeeId)

    def unfollow(self, followerId: int, followeeId: int) -> None:
        self.following[followerId].discard(followeeId)
