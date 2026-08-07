# B7 — arithmetic expansion $(( )) (POSIX §2.6.4). A self-contained
# recursive-descent expression parser feeding its result back into the
# expander. Nothing to port; minishell has no arithmetic anywhere.
#
# The overflow cases pair with unit/libft/test_ft_ovf.c: signed overflow is
# UB, and at -O2 the compiler assumes it cannot happen, so $((LONG_MAX+1))
# must be caught rather than computed.
#
# Two cases here go BEYOND what dash does, deliberately — if you sanity-check
# this file by pointing SH42_BIN at /bin/dash, expect these to fail there:
#   - increment and decrement: dash has no ++/--, but 42SH_TODO's B7 lists
#     them explicitly in the operator set
#   - overflow is reported rather than wrapped: dash wraps silently

=== simple arithmetic [B7]
--- run
echo $((1 + 2))
echo $((10 - 4))
echo $((6 * 7))
echo $((20 / 3))
echo $((20 % 3))
--- out
3
6
42
6
2
--- status 0

=== unary minus and plus [B7]
--- run
echo $((-5))
echo $((+5))
echo $((- -5))
--- out
-5
5
5
--- status 0

=== precedence follows C [B7]
--- run
echo $((2 + 3 * 4))
echo $((2 * 3 + 4))
echo $((10 - 2 - 3))
echo $((2 + 10 / 5))
--- out
14
10
5
4
--- status 0

=== parentheses override precedence [B7]
--- run
echo $(((2 + 3) * 4))
echo $((2 * (3 + 4)))
--- out
20
14
--- status 0

=== comparison operators yield 1 or 0 [B7]
--- run
echo $((1 < 2))
echo $((2 < 1))
echo $((2 <= 2))
echo $((3 > 2))
echo $((3 >= 4))
echo $((1 == 1))
echo $((1 != 1))
--- out
1
0
1
1
0
1
0
--- status 0

=== logical and and or short circuit to 1 or 0 [B7]
--- run
echo $((1 && 1))
echo $((1 && 0))
echo $((0 || 1))
echo $((0 || 0))
echo $((!0))
echo $((!5))
--- out
1
0
1
0
1
0
--- status 0

=== bitwise operators [B7]
--- run
echo $((6 & 3))
echo $((6 | 3))
echo $((6 ^ 3))
echo $((~0))
echo $((1 << 4))
echo $((16 >> 2))
--- out
2
7
5
-1
16
4
--- status 0

=== variables are read without a dollar sign [B7]
--- run
x=5
echo $((x + 1))
echo $((x * x))
--- out
6
25
--- status 0

=== a dollar sign also works [B7]
--- run
x=5
echo $(($x + 1))
--- out
6
--- status 0

=== an unset variable counts as zero [B7]
--- run
unset x
echo $((x + 1))
--- out
1
--- status 0

=== an empty variable counts as zero [B7]
--- run
x=
echo $((x + 1))
--- out
1
--- status 0

=== assignment inside the expression sticks [B7]
--- run
echo $((x = 7))
echo $x
--- out
7
7
--- status 0

=== compound assignment operators [B7]
--- run
x=10
echo $((x += 5))
echo $((x -= 3))
echo $((x *= 2))
echo $((x /= 4))
echo $((x %= 4))
--- out
15
12
24
6
2
--- status 0

=== increment and decrement [B7]
--- run
x=5
echo $((x++))
echo $x
echo $((++x))
echo $x
echo $((x--))
echo $((--x))
--- out
5
6
7
7
7
5
--- status 0

=== the ternary operator [B7]
--- run
echo $((1 ? 10 : 20))
echo $((0 ? 10 : 20))
--- out
10
20
--- status 0

=== the comma operator [B7]
# Not in POSIX's operator set for $(( )) and not in 42SH_TODO's B7 list;
# bash and ksh have it, dash doesn't. Out of scope unless you decide
# otherwise — recorded so the omission is a choice.
--- skip out of scope: not required by POSIX or by 42SH_TODO's B7

=== whitespace inside the expression is ignored [B7]
--- run
echo $((   1   +   2   ))
--- out
3
--- status 0

=== arithmetic nests inside other expansions [B7 B3]
--- run
x=3
echo "result: $((x * 2))"
echo ${x:-$((1 + 1))}
--- out
result: 6
3
--- status 0

=== arithmetic can nest inside arithmetic [B7]
--- run
echo $(( $((2 + 3)) * 2 ))
--- out
10
--- status 0

=== leading zeros mean octal [B7]
--- run
echo $((010))
echo $((0x10))
--- out
8
16
--- status 0

=== division by zero is an error, not a crash [B7]
--- run
echo $((1 / 0))
--- out
--- err-nonempty
--- status nonzero

=== modulo by zero is an error, not a crash [B7]
--- run
echo $((1 % 0))
--- out
--- err-nonempty
--- status nonzero

=== a malformed expression is an error [B7]
--- run
echo $((1 +))
--- err-nonempty
--- status nonzero

=== an unbalanced parenthesis is an error [B7]
--- run
echo $((1 + (2))
--- err-nonempty
--- status nonzero

=== a non-numeric operand is an error [B7]
--- run
x=notanumber
echo $((x + 1))
--- err-nonempty
--- status nonzero

=== large values work up to the signed long range [B7]
--- run
echo $((9223372036854775807))
echo $((9223372036854775806 + 1))
echo $((-9223372036854775807 - 1))
--- out
9223372036854775807
9223372036854775807
-9223372036854775808
--- status 0

=== overflow is reported rather than wrapped [B7]
# LIBFT_42SH.md §4.8 calls this "cheap insurance for an evaluator who types
# $((9223372036854775807 + 1))". Wrapping silently is the failure mode;
# either a diagnostic or a saturated value beats undefined behaviour, but a
# wrap to a negative number means the checked-arithmetic helpers aren't
# wired in.
--- run
echo $((9223372036854775807 + 1)) 2>/dev/null | grep -c -- '-9223372036854775808' || true
--- out
0
--- status 0
