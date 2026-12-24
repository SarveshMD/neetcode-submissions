class Solution:
    def factorial(self, n: int) -> int:
        res = 1
        while (n > 0):
            res *= n
            n -= 1
        return res

    def uniquePaths(self, m: int, n: int) -> int:
        return int(self.factorial(m + n - 2) / (self.factorial(m - 1) * self.factorial(n - 1)))
