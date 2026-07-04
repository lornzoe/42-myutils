42 Minishell and Its Test Cases
by someone who has too much free time

***BONUS CASES MAY NOT BE SEPARATED FROM MANDATORY***

***USE YOUR EYEHOLES, I'M NOT LIABLE***

***LIST IS NON-EXHAUSTIVE***

***Also I didn't handle special characters like ; and \ (explicitly mentioned)***

***No sub-shelling examples because we only interpreted parantheses for AND/OR***

***We did not handle stuff like `${VAR}`; `cd -`; or `cd ~`; basically limited scope***

***Syntax errors: Throw errors to limit scope, but don't cast the net too wide!***

-----------------------------------------------------------------------------------

**0) Simple early test cases**
---
- Launch and Ctrl+D Minishell immediately; check valgrind
- Ctrl+C, hit enter many times, check for `echo $?` last return
- Empty strings should not add to history, but spaces are added
- `$notinenv` gets processed, expand to empty string and not do shit; check valgrind

-----------------------------------------------------------------------------------

**1) Pretty much required IMO or fight me at your own risk - FOR ALL INSTANCES, ALSO CHECK echo $? IF NON-ZERO EXPECTED**
---

ECHO WITH NO NEWLINE TO A PIPE
---
a) `echo -n aaa | cat -e`

BAD EXIT
---
b) `exit a a`

130 (OR ANY) CARRY FORWARD TO EXIT NO ARG
---
c) Ctrl+C; then `exit` with no arguments
--- Check return value is still preserved from last execution or signal

HINT HINT...
---
d) `cmdnotexist`; then `echo $? + $?` [BETTER HAVE HANDLED THIS OR ELSE...]

CTRL SIGNALS AND EOF CONDITION
---
e) Send each of SIGINT, SIGQUIT, and EOF marker in the following cases:

-> Nothing on readline prompt

-> Something on readline prompt

-> `cat` or `grep a` waiting for stdin

QUOTE TOKENIZATION HANDLING
---
f) `echo "IF YOU TOKENIZED THIS >> > < << OR THIS | || && ' ' you dum"`

g) `echo 'IF YOU TOKENIZED THIS >> > < << OR THIS | || && " " ur n $idot'`

h) `echo "    THIS SHOULD NOT TOUCH THE LEFT BOUNDARY"`

i) `echo 'WORD SHOULD BE FAR (>1 space) FROM THIS CHARACTER HERE>    ' WORD`

j) `echo LEFTHAND'            'RIGHTHAND        '<'/"            "/3`

EMPTY QUOTE AND/OR NULL UNQUOTED ARGUMENT EXPANSIONS
---
k) `ls "" ''`

l) `ls $notinenv`

m) `ls '$BetterNotHaveAFileWithDollar'`

EXPORT AND ENV NUANCES
---
n) `export 1 2 3 ! @ "d e" ''` [INVALID KEY VARIABLES]

o) `export` => look for `declare -x <KEY>="<VALUE>"` or `declare -x <LONEKEY>`

p) `env` => compare with above, also see if `export` listed the `_=` var

CD AND PWD FUN (NOT REALLY)
---
q) `cd bad BAD`

r) `cd srcs` => `pwd`

s) `cd /./././//////./././includes` => `pwd`

t) `cd ../../../../../../../../../../..` => `pwd`

UNSET PATH AND TWIDDLE THUMBS
Make a ./a.out that prints two different characters, locate to different folder
In sequence:
---
u) `unset PATH`

v) `export DIR1=<folder for first a.out> DIR2=<folder for second a.out>`

w) `export PATH=$DIR1:$DIR2`

x) `a.out`

y) `export PATH=$DIR2:$DIR1`

z) `a.out`

*ALSO CHECK IF THE BUILT-INS ARE STILL FUNCTIONAL AFTER EXITING PATH!!!

DON'T QUIT YET
---
A) `>OUT /usr/bin/ls >OUT2 >OUT3`

B) `<OUT3 cat`

C) `/bin/ls >>OUT3` then `cat OUT3` and check for appending

D) `cat <Makefile OUT3 | cat -e`

E) `cat <<EOF` => contents should expand

F) `cat <<'E'O"F"` => contents should NOT expand and delimiter is still EOF

G) `cat <<""EOF''` => same as per before

FD NUMBERS IS WHY YOU TOKENIZE SPACES (OR THROW ERROR IF CHOOSING NOT TO HANDLE?)
---
H) `echo a 1 >OUTFILE`

I) `echo a 1>OUTFILE` => COMPARE WITH ABOVE

PIPE CONCURRENCY
---
J) `echo A >OUT | echo B >OUT | echo C >OUT` => then check contents of `cat OUT`

K) TRY THE ABOVE MULTIPLE TIMES!!!

L) `eco A>OUT|ech B>OUT|echo C>OUT` => then check contents of `cat OUT`

M) TRY THE ABOVE MULTIPLE TIMES!!!

-----------------------------------------------------------------------------------

**2) Pedantic cases (i.e. maaaaaaybe construed to be in scope)**
---

ECHO ARGUMENT FLAG TESTING
---
a) `echo -nnnnnn -n -n -nn -n konichiwa!!! -n owo`

SIGNAL PRINTING MESSAGES FOR ORS AND PIPES (WITH PARTIAL NON-BLOCKING)
---
b) `cat || cat || cat`

c) `cat | cat | cat`

d) `cat | echo a | cat`

--- Test 2b/c/d with Ctrl+C vs. Ctrl+\ vs. Ctrl+D - do you know the differences?
Check `echo $?` return value and signal printing messages

EXIT SIGNED LONG LONG AND THAT ONE STUPID SCENARIO
---
e) `exit 9223372036854775807`

f) `exit -9223372036854775807`

g) `exit 9223372036854775808`

h) `exit 5 a`

--- Test 2e/f/g/h `echo $?` return values, don't forget to relaunch except for 2h

I HAVE NO ENVIRONMENT AND I MUST SEG FAULT
Quit current instance of minishell, then
---
i) `env -i ./minishell` => then check `echo $USER` / `env` / `export` / `unset $USER`

SHELL-CEPTION
---
k) run minishell within minishell and then check `$SHLVL` expansion

FD NUM FUCKERY - CHECK FOR ERROR (IF ANY) AND echo $? TOO
---
l) `1>2>3` or `1>>2>>3` or `<<1<<2`

m) `echo 2147483648>OUT` => then check contents of `cat OUT`

n) `echo 2147483647>OUT`

REDIRECT RIP - CHECK FOR ERROR AND echo $? TOO
---
o) `echo THISNEVERPRINTS >*`

p) `./minishell YouDontLaunchThis >$notinenv`

q) `export USER="LEFT RIGHT" && cat THISNEVEREXECUTES >$USER`

HEREDOC INTERRUPTIONS
---
r) `<<HEREDOC` => then Ctrl+C -> check for ^C and `echo $?`

s) `<<HEREDOC` => then Ctrl+D -> check for error printing? and `echo $?`

t) `<<HEREDOC` => then Ctrl+\

u) `<<HD1 <<HD2 <<HD3` => Do 1 or 2 Ctrl+D then Ctrl+C and laugh at extra newline

GLOB SORTING AND ORDERING
---
v) `echo * ** ***` => Check for ordering (minimally ASCII?) and 3 distinct arrays

ARGUMENT WORD-SPLITTING AND SPACE-TRIM ON UNQUOTED EXPANSIONS
---
w) `export LeftNoTouch="  T T" && ls a$LeftNoTouch'b'` => compare listed arguments

x) `export RightNoTouch="T T " && ls a$RightNoTouch'b'` => compare listed arguments

y) `export OuterSpaceTrim="     T T     " && echo $OuterSpaceTrim | cat -e`

z) `export OuterSpaceTrim="     T T     " && echo a$OuterSpaceTrim'b' | cat -e`

NULL ARGUMENT EXPANSIONS WITH AND WITHOUT QUOTES
---
A) `echo a$notinenv''DidThisDisappear?`

B) `echo a"$notinenv"DidThisDisappear?`

EXPANSION ORDER AND EXPORT IN CHILD PROCESS CHECK
---
D) `export a=555 && echo $a`

E) `cat <<EOF && cat <<EOF2'' && export hdexp="LOOK AT ME" && cat <<EOF3 && cat <<""EOF4`
=> then feed `$hdexp` and complete respective EOF for each heredoc, observe output

F) `export USER=YouMessedUp | export PWD=ThisShouldNotOverwrite` then `echo $USER $PWD`

EXPORT OF KEYS WITHOUT VALUES SHOULD NOT REPLACE KEYS WITH VALUES... UNLESS
---
G) `export PWD=666 PWD=555 PWD` then `echo $PWD`

H) `export PWD` then `echo $PWD` immediately; check for valgrind leaks

I) `export PWD=` then `echo $PWD` immediately

RUN EXTERNAL BINARIES WITH MINISHELL
---
J) `top`

K) `htop`

L) `code .`

CAUTION: IF RUNNING WITH VALGRIND AND SOME OPTIONS, CERTAIN BINARIES WILL CRASH

INTERPRETING EXECUTABLE PATHS AND STATUS WITH MINISHELL - CHECK FOR ERROR (IF ANY) AND echo $? TOO
---
M) In submission directory, `minishell` => should not launch, `echo $?` should return 127

N) `/minishell` => should not launch, `echo $?` should return 127

O) In submission directory, `./srcs` or any valid folder of choice => `echo $?` should return 126

AND/OR CHECKS - PRECEDENCE PARSING IN CORRECT ORDER
---
P) `echo a || echo b && echo c | echo d`

Q) `echo a && echo b || echo c | echo d`

R) `echo a && echo b && ((echo c || echo d && (echo e && echo f || (echo g && echo h) && echo i) || echo j) && echo k) && echo l`

ANSI-C QUOTING AND LOCALE-SPECIFIC TRANSLATIONS
---
S) `echo $'$'$'$'$'$'$`

T) `echo $"$"$"$"$"$"$`

CONSIDER: `\` ESCAPE CHARACTERS AND LOCALE IS LIKELY OUT OF SCOPE,
BUT STRIPPING EXCESS `$` CAN BE TAKEN CARE OF EASILY AT TOKENIZING / QUOTE STRIPPING STAGE

HORIZONTAL TAB CHARACTER SUPPORT
---
U) `echo  a  b  c       d  e` => NOTE: COPY PASTE MAY NOT WORK.

USE Ctrl+V then Tab to key in the `\t` character in shells for testing.

AMBIGUOUS REDIRECTS
---
V) `export USER="THIS DOESN'T EXECUTE" >$novarinenv` => ARGUMENT DESTRUCTION FROM EXPANSION OF NO ENV

W) `export A="LEFT RIGHT"` then `export USER="THIS DOESN'T EXECUTE" >$A` => WORD-SPLITTING FROM EXPANSION

-----------------------------------------------------------------------------------

**3) Asshole cases (i.e. probably considered out of scope by reasonable human bean)**
---
For everything below, it serves as food for thought - to challenge the robustness of your implementation.
They're not impossible cases to handle, but may require a massive revamp of certain functionalities or new features being added.

a) `cd` minishell to test folder, delete folder with `rm -rf ../<fol>`, and check `pwd`

b) Run 2 minishell instances and then run multiple heredocs at the same time

c) `cat Makefile | cat 3>OUTFILE` or `cat 3>OUTFILE 4>OUTFILE2 5>OUTFILE3`
--- laugh if minishell exits (guess why?)

d) Create a.out that writes to custom fd number (N) and check against actual `N>OUT`

e) Create fucked up filenames with * in them and then do `echo "*"*'*'` for e.g.

f) `<<< HERESTR` => [PLEASE STICK TO EVALUATION SHEET AND PDF]

new_addition) `export a=" " && rm -rf ../minishell >d$a'c'`

new_addition2) `echo >/dev/full` or `export >/dev/full` or `pwd >/dev/full` or `env >/dev/full && echo $?`
