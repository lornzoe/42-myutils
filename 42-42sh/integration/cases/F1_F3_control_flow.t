# F1 — reserved-word recognition (POSIX §2.4, §2.3)
# F2 — if / elif / else / fi (POSIX §2.9.4)
# F3 — while / until, plus break and continue
#
# 42SH_TODO on F1: the reserved words only count as reserved in command
# position — `echo if` must still print `if`. That context sensitivity is the
# actual work, not the token list.

# -------------------------------------------------------------------- F1 ---

=== a reserved word is ordinary when it is not in command position [F1]
--- run
echo if then else fi while until do done for in case esac
--- out
if then else fi while until do done for in case esac
--- status 0

=== a reserved word is ordinary as an argument to a builtin [F1]
--- run
x=done
echo $x
--- out
done
--- status 0

=== a quoted reserved word in command position is not reserved [F1]
--- run
'if' 2>/dev/null || echo "tried to run a command called if"
--- out
tried to run a command called if
--- status 0

=== a reserved word can be a filename [F1]
--- run
echo contents > done
cat done
--- out
contents
--- status 0

=== a reserved word after a control operator IS in command position [F1]
--- run
true && if true; then echo nested; fi
--- out
nested
--- status 0

=== an unterminated compound command is a syntax error [F1]
--- run
if true; then echo x
--- err-nonempty
--- status nonzero

# -------------------------------------------------------------------- F2 ---

=== if runs the then branch on a zero status [F2]
--- run
if true; then echo yes; fi
--- out
yes
--- status 0

=== if skips the then branch on a non-zero status [F2]
--- run
if false; then echo yes; fi
echo after
--- out
after
--- status 0

=== else runs when the condition fails [F2]
--- run
if false; then echo yes; else echo no; fi
--- out
no
--- status 0

=== elif chains are tried in order [F2]
--- run
x=2
if [ "$x" = 1 ]; then echo one
elif [ "$x" = 2 ]; then echo two
elif [ "$x" = 3 ]; then echo three
else echo other
fi
--- out
two
--- status 0

=== the else of an elif chain runs when nothing matched [F2]
--- run
x=9
if [ "$x" = 1 ]; then echo one
elif [ "$x" = 2 ]; then echo two
else echo other
fi
--- out
other
--- status 0

=== the condition may be a list, and only the last status counts [F2]
--- run
if false; true; then echo taken; fi
--- out
taken
--- status 0

=== the condition may be a pipeline [F2]
--- run
if echo hello | grep -q hello; then echo found; fi
--- out
found
--- status 0

=== an if with no branch taken has exit status zero [F2]
--- run
false
if false; then echo x; fi
echo $?
--- out
0
--- status 0

=== the exit status of an if is the status of the branch that ran [F2]
--- run
if true; then false; fi
echo $?
--- out
1
--- status 0

=== ifs nest [F2]
--- run
if true; then
	if false; then echo inner-yes; else echo inner-no; fi
fi
--- out
inner-no
--- status 0

=== an if can be redirected as a unit [F2]
--- run
if true; then echo captured; fi > out.txt
cat out.txt
--- out
captured
--- status 0

# -------------------------------------------------------------------- F3 ---

=== while loops until the condition fails [F3]
--- run
i=0
while [ $i -lt 3 ]; do
	echo $i
	i=$((i + 1))
done
--- out
0
1
2
--- status 0

=== a while whose condition fails immediately runs zero times [F3]
--- run
while false; do echo never; done
echo after
--- out
after
--- status 0

=== until is while's inverse [F3]
--- run
i=0
until [ $i -ge 3 ]; do
	echo $i
	i=$((i + 1))
done
--- out
0
1
2
--- status 0

=== break leaves the loop [F3]
--- run
i=0
while true; do
	i=$((i + 1))
	if [ $i -ge 3 ]; then break; fi
done
echo $i
--- out
3
--- status 0

=== continue skips to the next iteration [F3]
--- run
i=0
while [ $i -lt 5 ]; do
	i=$((i + 1))
	if [ $i = 3 ]; then continue; fi
	echo $i
done
--- out
1
2
4
5
--- status 0

=== break n leaves n levels of loop [F3]
--- run
i=0
while [ $i -lt 3 ]; do
	i=$((i + 1))
	j=0
	while [ $j -lt 3 ]; do
		j=$((j + 1))
		break 2
	done
done
echo "$i $j"
--- out
1 1
--- status 0

=== the exit status of a loop is that of its last command [F3]
--- run
while false; do :; done
echo $?
i=0
while [ $i -lt 1 ]; do i=1; false; done
echo $?
--- out
0
1
--- status 0

=== a loop can be piped [F3]
--- run
i=0
while [ $i -lt 3 ]; do echo $i; i=$((i + 1)); done | tr '\n' '-'
echo
--- out
0-1-2-
--- status 0

=== a loop can be redirected [F3]
--- run
i=0
while [ $i -lt 2 ]; do echo line$i; i=$((i + 1)); done > loop.txt
cat loop.txt
--- out
line0
line1
--- status 0

=== a loop can read from a redirected stdin [F3 PB]
--- setup
printf 'alpha\nbeta\ngamma\n' > words.txt
--- run
while read -r w; do echo "[$w]"; done < words.txt
--- out
[alpha]
[beta]
[gamma]
--- status 0

=== loops nest [F3]
--- run
i=0
while [ $i -lt 2 ]; do
	j=0
	while [ $j -lt 2 ]; do
		echo "$i$j"
		j=$((j + 1))
	done
	i=$((i + 1))
done
--- out
00
01
10
11
--- status 0

=== break outside a loop is an error or a no-op, never a crash [F3]
--- run
break 2>/dev/null
echo survived
--- out
survived
--- status 0
