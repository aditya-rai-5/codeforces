from collections import deque
from multiprocessing.connection import answer_challenge


def solve(x: deque[int], y: deque[int]) -> bool:
    for i in range(len(x)):
        if x[i] >= y[i]:
            return False

    return True


T = int(input())
for _ in range(T):
    n = int(input())
    a = deque(map(int, input().split()))
    b = deque(map(int, input().split()))
    c = deque(map(int, input().split()))

    ans_a = 0
    for i in range(n):
        if solve(a, b):
            ans_a += 1

        a.append(a.popleft())

    ans_c = 0
    for i in range(n):
        if solve(b, c):
            ans_c += 1

        c.append(c.popleft())

    print(ans_a * ans_c * n)




 