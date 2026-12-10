#!/usr/bin/env bash
# Pouziti: ./spust-testy.sh <prelozeny program> <slozka s testy ulohy>
# Priklad: ./spust-testy.sh ./program test-1/sklad
prog="$1"; dir="$2"
if [ -z "$prog" ] || [ -z "$dir" ]; then
    echo "Pouziti: $0 <program> <slozka s testy>"
    exit 2
fi
ok=0; bad=0
for t in "$dir"/*/; do
    eval "args=($(cat "$t/args"))"
    "$prog" "${args[@]}" < "$t/stdin" > /tmp/upr-out.txt
    code=$?
    if cmp -s /tmp/upr-out.txt "$t/stdout" && [ "$code" = "$(cat "$t/exitcode")" ]; then
        echo "OK    $t"
        ok=$((ok + 1))
    else
        echo "CHYBA $t (navratovy kod $code, ocekavany $(cat "$t/exitcode"))"
        diff "$t/stdout" /tmp/upr-out.txt | head -20
        bad=$((bad + 1))
    fi
done
echo "Proslo $ok, neproslo $bad"
