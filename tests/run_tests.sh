#!/bin/bash
# Compares the summary lines of each algorithm with verified values.
fail=0
check() {  # arguments: switch cost, expected lines
    actual=$(./scheduler samples/basic.txt 2 "$1" | grep '^Avg')
    if diff <(echo "$2") <(echo "$actual"); then
        echo "PASS: switch cost $1"
    else
        echo "FAIL: switch cost $1"
        fail=1
    fi
}
check 0 "Avg waiting 4.75 | Avg turnaround 8.75 | Avg response 4.75 | Switches 3 | CPU 100.0%
Avg waiting 4.00 | Avg turnaround 8.00 | Avg response 4.00 | Switches 3 | CPU 100.0%
Avg waiting 3.00 | Avg turnaround 7.00 | Avg response 0.50 | Switches 5 | CPU 100.0%
Avg waiting 5.00 | Avg turnaround 9.00 | Avg response 1.50 | Switches 8 | CPU 100.0%
Avg waiting 5.50 | Avg turnaround 9.50 | Avg response 5.50 | Switches 3 | CPU 100.0%
Avg waiting 5.25 | Avg turnaround 9.25 | Avg response 4.25 | Switches 4 | CPU 100.0%
Avg waiting 5.50 | Avg turnaround 9.50 | Avg response 0.00 | Switches 7 | CPU 100.0%"
check 1 "Avg waiting 6.25 | Avg turnaround 10.25 | Avg response 6.25 | Switches 3 | CPU 84.2%
Avg waiting 5.50 | Avg turnaround 9.50 | Avg response 5.50 | Switches 3 | CPU 84.2%
Avg waiting 6.25 | Avg turnaround 10.25 | Avg response 2.00 | Switches 5 | CPU 76.2%
Avg waiting 11.25 | Avg turnaround 15.25 | Avg response 3.00 | Switches 8 | CPU 66.7%
Avg waiting 7.00 | Avg turnaround 11.00 | Avg response 7.00 | Switches 3 | CPU 84.2%
Avg waiting 7.75 | Avg turnaround 11.75 | Avg response 6.25 | Switches 4 | CPU 80.0%
Avg waiting 10.50 | Avg turnaround 14.50 | Avg response 1.50 | Switches 7 | CPU 69.6%"
exit $fail
