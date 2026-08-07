# C3 — process substitution <() and >().
#
# 42SH_TODO is explicit that POSIX does not specify this: it's a bash/ksh
# extension that the 42sh subject lists anyway. It builds on C1's fork/pipe
# machinery, with a /dev/fd/N-style path exposed instead of captured text.
#
# dash has no process substitution, so sanity-checking this file against
# /bin/dash will fail every case. Use bash as the reference for these:
#     SH42_BIN=/bin/bash ./integration/run_integration.sh C3_
# The runner's oracle default is still dash; that only affects `--- oracle`
# cases, and there are none here for exactly this reason.

=== <() presents a command's output as a readable path [C3]
--- run
cat <(echo hello)
--- out
hello
--- status 0

=== the substituted word looks like a path [C3]
--- run
echo <(true) | grep -c '^/'
--- out
1
--- status 0

=== two input substitutions can be used at once [C3]
--- run
diff <(printf 'a\nb\n') <(printf 'a\nb\n') && echo identical
--- out
identical
--- status 0

=== diff of two differing substitutions reports a difference [C3]
--- run
diff <(printf 'a\n') <(printf 'b\n') > /dev/null || echo differs
--- out
differs
--- status 0

=== an input substitution can be redirected onto stdin [C3]
--- run
tr a-z A-Z < <(echo lower)
--- out
LOWER
--- status 0

=== >() consumes what is written to it [C3]
--- run
echo written > >(cat > captured.txt)
sleep 1
cat captured.txt
--- out
written
--- status 0

=== a process substitution can appear alongside ordinary arguments [C3]
--- setup
printf 'x\n' > real.txt
--- run
cat real.txt <(echo synthetic)
--- out
x
synthetic
--- status 0

=== the substituted process runs concurrently, not to completion first [C3]
# A large stream must not have to fit in a pipe buffer before the reader
# starts — a naive "capture it all, then hand over a temp file" shortcut
# passes the small cases above and deadlocks or truncates here.
--- run
wc -l < <(seq 1 100000)
--- out
100000
--- status 0

=== nested inside a command substitution [C3 C1]
--- run
echo "$(cat <(echo nested))"
--- out
nested
--- status 0

=== an unsupported process substitution must fail loudly, not silently [C3]
# If you decide to scope C3 out (42SH_TODO lists it as Medium, and it is the
# one item in Stage C that POSIX does not require), the shell should report a
# syntax error rather than quietly running something else. Delete this case
# if you implement C3.
--- skip only relevant if C3 is scoped out; see the comment
