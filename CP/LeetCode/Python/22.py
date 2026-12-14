# 22. Generate Parentheses


class Solution:
    def generateParenthesis(self, n: int) -> list[str]:
        result = []

        def build(current: str, left: int, right: int) -> None:
            if len(current) == 2 * n:
                result.append(current)
                return
            if left < n:
                build(current + "(", left + 1, right)
            if right < left:
                build(current + ")", left, right + 1)

        build("", 0, 0)
        return result
