# Time: O(n)
# Space: O(n)
# Topic: Monotonic Stack, Math, Geometry
class Solution:
    def getCollisionTimes(self, cars: list[list[int]]) -> list[float]:
        times = [-1.0] * len(cars)
        ahead = []
        for i in range(len(cars) - 1, -1, -1):
            position, speed = cars[i]
            while ahead:
                j = ahead[-1]
                if speed > cars[j][1]:
                    meeting = (cars[j][0] - position) / (speed - cars[j][1])
                    # Car j must still be driving on its own at that time.
                    if times[j] < 0 or meeting <= times[j]:
                        times[i] = meeting
                        break
                ahead.pop()
            ahead.append(i)
        return times
