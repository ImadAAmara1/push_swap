#!/usr/bin/env bash
# Black-box regression tests for the parsing stage of push_swap.
# Usage: bash test_push_swap_parser.sh ./push_swap
#        bash test_push_swap_parser.sh ./a.out
#
# At this stage, valid inputs should produce no stdout because the sorting
# operations have not been implemented yet. Invalid inputs should print exactly
# "Error\n" to stderr and exit with status 1.

set -u

BIN="${1:-./push_swap}"

if [[ ! -x "$BIN" ]]; then
    printf 'Erreur: executable introuvable ou non executable: %s\n' "$BIN" >&2
    printf 'Usage: bash %s ./push_swap\n' "$0" >&2
    exit 2
fi

TMP_DIR=$(mktemp -d) || exit 2
trap 'rm -rf "$TMP_DIR"' EXIT

PASS=0
FAIL=0
TOTAL=0

run_case()
{
    local name="$1"
    local expected_status="$2"
    local expected_stderr="$3"
    shift 3

    TOTAL=$((TOTAL + 1))

    "$BIN" "$@" >"$TMP_DIR/stdout" 2>"$TMP_DIR/stderr"
    local actual_status=$?

    : > "$TMP_DIR/expected_stdout"
    if [[ "$expected_stderr" == "Error" ]]; then
        printf 'Error\n' > "$TMP_DIR/expected_stderr"
    else
        : > "$TMP_DIR/expected_stderr"
    fi

    local stdout_ok=0
    local stderr_ok=0
    local status_ok=0

    [[ ! -s "$TMP_DIR/stdout" ]] && stdout_ok=1
    cmp -s "$TMP_DIR/expected_stderr" "$TMP_DIR/stderr" && stderr_ok=1
    [[ "$actual_status" -eq "$expected_status" ]] && status_ok=1

    if [[ "$stdout_ok" -eq 1 && "$stderr_ok" -eq 1 && "$status_ok" -eq 1 ]]; then
        PASS=$((PASS + 1))
        printf 'PASS  %s\n' "$name"
    else
        FAIL=$((FAIL + 1))
        printf 'FAIL  %s\n' "$name"
        printf '      exit: attendu=%s obtenu=%s\n' "$expected_status" "$actual_status"
        if [[ "$stdout_ok" -ne 1 ]]; then
            printf '      stdout inattendu:\n'
            cat -A "$TMP_DIR/stdout"
        fi
        if [[ "$stderr_ok" -ne 1 ]]; then
            printf '      stderr attendu:\n'
            cat -A "$TMP_DIR/expected_stderr"
            printf '      stderr obtenu:\n'
            cat -A "$TMP_DIR/stderr"
        fi
    fi
}

printf '\n=== 1. Arguments absents / vides ===\n'
run_case 'P01 aucun argument' 0 ''
run_case 'P02 argument vide' 1 'Error' ''
run_case 'P03 argument espaces' 1 'Error' '   '
run_case 'P04 argument espaces multiples' 1 'Error' '        '

printf '\n=== 2. Stratégies et benchmark ===\n'
run_case 'P05 simple' 0 '' --simple 5 4 3
run_case 'P06 medium' 0 '' --medium 5 4 3
run_case 'P07 complex' 0 '' --complex 5 4 3
run_case 'P08 adaptive explicite' 0 '' --adaptive 5 4 3
run_case 'P09 adaptive par defaut' 0 '' 5 4 3
run_case 'P10 bench seul' 0 '' --bench 5 4 3
run_case 'P11 strategie puis bench' 0 '' --simple --bench 5 4 3
run_case 'P12 bench puis strategie' 0 '' --bench --simple 5 4 3
run_case 'P13 strategie seule sans nombre' 1 'Error' --simple
run_case 'P14 bench seul sans nombre' 1 'Error' --bench
run_case 'P15 strategie et bench sans nombre' 1 'Error' --simple --bench

printf '\n=== 3. Flags invalides ou repetes ===\n'
run_case 'P16 deux strategies identiques' 1 'Error' --simple --simple 5 4
run_case 'P17 deux strategies differentes' 1 'Error' --simple --medium 5 4
run_case 'P18 complex puis adaptive' 1 'Error' --complex --adaptive 5 4
run_case 'P19 bench repete' 1 'Error' --bench --bench 5 4
run_case 'P20 flag inconnu' 1 'Error' --unknown 5 4
run_case 'P21 mauvaise casse du flag' 1 'Error' --Simple 5 4
run_case 'P22 flag inconnu apres strategie' 1 'Error' --simple --unknown 5 4
run_case 'P23 flag apres premier nombre' 1 'Error' 5 --simple 4

printf '\n=== 4. Entiers valides et limites ===\n'
run_case 'P24 zero' 0 '' 0
run_case 'P25 plus un' 0 '' +1
run_case 'P26 moins un' 0 '' -1
run_case 'P27 plus zero' 0 '' +0
run_case 'P28 moins zero' 0 '' -0
run_case 'P29 zeros initiaux' 0 '' 000001
run_case 'P30 zeros initiaux negatifs' 0 '' -000001
run_case 'P31 INT_MAX' 0 '' 2147483647
run_case 'P32 INT_MIN' 0 '' -2147483648

printf '\n=== 5. Depassements de int ===\n'
run_case 'P33 INT_MAX plus un' 1 'Error' 2147483648
run_case 'P34 INT_MAX plus deux' 1 'Error' 2147483649
run_case 'P35 INT_MIN moins un' 1 'Error' -2147483649
run_case 'P36 INT_MIN moins deux' 1 'Error' -2147483650
run_case 'P37 grand positif' 1 'Error' 999999999999999999
run_case 'P38 grand negatif' 1 'Error' -999999999999999999
run_case 'P39 au dela de LONG_MAX 64 bits' 1 'Error' 9223372036854775808
run_case 'P40 au dela de LONG_MIN 64 bits' 1 'Error' -9223372036854775809

printf '\n=== 6. Signes invalides ===\n'
run_case 'P41 signe plus seul' 1 'Error' +
run_case 'P42 signe moins seul' 1 'Error' -
run_case 'P43 double plus' 1 'Error' ++1
run_case 'P44 double moins' 1 'Error' --1
run_case 'P45 plus puis moins' 1 'Error' +-1
run_case 'P46 moins puis plus' 1 'Error' -+1
run_case 'P47 signe final plus' 1 'Error' '1+'
run_case 'P48 signe final moins' 1 'Error' '1-'

printf '\n=== 7. Caracteres non numeriques ===\n'
run_case 'P49 alphabet' 1 'Error' abc
run_case 'P50 chiffres puis lettres' 1 'Error' 12abc
run_case 'P51 lettres puis chiffres' 1 'Error' abc12
run_case 'P52 decimal point' 1 'Error' 12.5
run_case 'P53 virgule' 1 'Error' 12,5
run_case 'P54 lettre au milieu' 1 'Error' 1a2
run_case 'P55 deux tirets' 1 'Error' --
run_case 'P56 signe puis lettres' 1 'Error' +abc

printf '\n=== 8. ft_split / arguments multiples ===\n'
run_case 'P57 liste dans un seul argument' 0 '' '3 2 1'
run_case 'P58 espaces au debut et a la fin' 0 '' ' 3 2 1 '
run_case 'P59 espaces multiples' 0 '' '3    2     1'
run_case 'P60 arguments melanges' 0 '' '3 2' 1
run_case 'P61 premier argument avec espaces' 0 '' 3 '2 1'
run_case 'P62 plusieurs arguments avec espaces' 0 '' '3 2' '1 0'
run_case 'P63 argument vide au milieu' 1 'Error' '3 2' '' 1
run_case 'P64 argument blanc au milieu' 1 'Error' '3' '   ' '2'
run_case 'P65 caractere invalide dans liste' 1 'Error' '3a 2 1'
run_case 'P66 tabulation dans un token' 1 'Error' $'3\t2'

printf '\n=== 9. Doublons numeriques ===\n'
run_case 'P67 doublon simple' 1 'Error' 1 1
run_case 'P68 doublon non adjacent' 1 'Error' 5 4 5
run_case 'P69 doublon zero' 1 'Error' 0 0
run_case 'P70 nombres distincts' 0 '' 1 2 3 4
run_case 'P71 representations +1 et 1' 1 'Error' +1 1
run_case 'P72 representations 01 et 1' 1 'Error' 01 1
run_case 'P73 representations -0 et 0' 1 'Error' -0 0
run_case 'P74 doublon entre arguments groupes' 1 'Error' '1 2' 3 2
run_case 'P75 deux groupes distincts' 0 '' '1 2' '3 4'

printf '\n=== 10. Grandes entrees ===\n'
HUGE_POS=$(printf '%*s' 500 '' | tr ' ' '9')
HUGE_NEG="-$HUGE_POS"
run_case 'P76 nombre de 500 chiffres positif' 1 'Error' "$HUGE_POS"
run_case 'P77 nombre de 500 chiffres negatif' 1 'Error' "$HUGE_NEG"

# Generate 500 unique values. This checks parsing/allocation volume only;
# no sorting operations are expected at this implementation stage.
if command -v shuf >/dev/null 2>&1; then
    mapfile -t RANDOM_INPUTS < <(shuf -i 0-100000 -n 500)
    run_case 'P78 500 entiers distincts aleatoires' 0 '' "${RANDOM_INPUTS[@]}"
else
    printf 'SKIP  P78 shuf indisponible\n'
fi

printf '\n=== Resultat ===\n'
printf 'Total: %d | PASS: %d | FAIL: %d\n' "$TOTAL" "$PASS" "$FAIL"

if [[ "$FAIL" -ne 0 ]]; then
    exit 1
fi
exit 0
