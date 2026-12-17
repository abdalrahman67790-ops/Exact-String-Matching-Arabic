# Exact String Matching on Arabic

Comparative performance evaluation of KMP, Boyer-Moore-Horspool, and Aho-Corasick on Arabic and English text using C++.

## Algorithms
- Naive Baseline
- Knuth-Morris-Pratt (KMP)
- Boyer-Moore-Horspool (BMH)
- Aho-Corasick (Multi-pattern)

## Results at 500,000 characters

### Arabic
- Naive: 9.87 ms (7813 matches)
- KMP: 5.31 ms
- BMH: 5.26 ms
- Aho-Corasick: 31.14 ms (31251 matches)

### English
- Naive: 10.06 ms (12500 matches)
- KMP: 4.08 ms
- BMH: 5.53 ms
- Aho-Corasick: 27.84 ms (50000 matches)

## Conclusion
KMP and BMH are both ~2x faster than Naive. BMH was slightly faster on Arabic, KMP was faster on English.

## Team
Abdelrahman Mohamed Abdelhamid, Abdullah Alaa Abu El-Maaty, Gamal Ashraf Gamal, Abdullah Hassan Bedir, Moaz Amr Mohamed
Faculty of Artificial Intelligence
