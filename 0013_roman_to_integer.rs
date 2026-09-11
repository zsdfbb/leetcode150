// LeetCode 13. 罗马数字转整数 (Roman to Integer)
//
// 题目描述：
// 罗马数字包含以下七种字符：I，V，X，L，C，D 和 M。
// 字符          数值
// I             1
// V             5
// X             10
// L             50
// C             100
// D             500
// M             1000
// 例如，罗马数字 2 写做 II ，即为两个并列的 1。12 写做 XII ，即为 X + II 。
// 27 写做 XXVII, 即为 XX + V + II 。
// 通常情况下，罗马数字中小的数字在大的数字的右边。但也存在特例：
// I 可以放在 V (5) 和 X (10) 的左边，来表示 4 和 9。
// X 可以放在 L (50) 和 C (100) 的左边，来表示 40 和 90。
// C 可以放在 D (500) 和 M (1000) 的左边，来表示 400 和 900。
// 给定一个罗马数字，将其转换成整数。
//
// 示例：
// 输入：s = "III"
// 输出：3
//
// 输入：s = "IV"
// 输出：4

struct Solution;

impl Solution {
    pub fn roman_to_int(s: String) -> i32 {
        let val = |c: char| -> i32 {
            match c {
                'I' => 1,
                'V' => 5,
                'X' => 10,
                'L' => 50,
                'C' => 100,
                'D' => 500,
                'M' => 1000,
                _ => 0,
            }
        };

        let chars: Vec<char> = s.chars().collect();
        let n = chars.len();
        let mut total = 0;
        for i in 0..n - 1 {
            if val(chars[i]) < val(chars[i + 1]) {
                total -= val(chars[i]);
            } else {
                total += val(chars[i]);
            }
        }
        total + val(chars[n - 1])
    }
}

fn main() {
    assert_eq!(Solution::roman_to_int("III".to_string()), 3);
    println!("✓ 测试1通过: III = 3");

    assert_eq!(Solution::roman_to_int("IV".to_string()), 4);
    println!("✓ 测试2通过: IV = 4");

    assert_eq!(Solution::roman_to_int("IX".to_string()), 9);
    println!("✓ 测试3通过: IX = 9");

    assert_eq!(Solution::roman_to_int("LVIII".to_string()), 58);
    println!("✓ 测试4通过: LVIII = 58");

    assert_eq!(Solution::roman_to_int("MCMXCIV".to_string()), 1994);
    println!("✓ 测试5通过: MCMXCIV = 1994");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 一次扫描。遇到"小数字在左、大数字在右"时（即减法规则 IV/IX/XL/XC/CD/CM），
// 做减法；其余情况做加法。
//
// 图示：
//
//     s = "MCMXCIV"
//
//     ┌─────────────────────────────────────────┐
//     │  字符:  M   C   M   X   C   I   V      │
//     │  数值: 1000 100 1000 10  100  1   5   │
//     │  规则:  +   -    +   -   -   -   +   │
//     │  累加: 1000 900 1900 1890 1790 1789 1794│
//     └─────────────────────────────────────────┘
//
//     判定方式：当前字符值 < 下一个字符值 → 减法；否则加法。
//     最后一个字符单独加（因为没有"下一个"了）。
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)（字典大小固定，与输入长度无关）。