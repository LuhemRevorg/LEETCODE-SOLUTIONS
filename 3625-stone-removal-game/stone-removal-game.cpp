class Solution {
public:
    bool canAliceWin(int n) {
        bool turn = false;

        for (int i = 10; i > 0; --i) {
            if (n < i) return turn;
            n-=i;
            turn=!turn;
        }
        return false;
    }
};
