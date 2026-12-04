#!/bin/bash
###############################################################################
#                                                                             #
#   tester.sh - Tester para push_swap (42 Barcelona)                        #
#                                                                             #
#   Uso:                                                                    #
#     ./tester.sh                 -> corre todos los tests                 #
#     ./tester.sh --quick         -> salta los tests grandes (3000/5000)   #
#     ./tester.sh --no-leaks      -> salta valgrind                        #
#     PS_DIR=../otra_ruta ./tester.sh   -> ejecuta el proyecto en otra ruta#
#                                                                             #
#   Requisitos: bash, make, python3 (para validar las operaciones).        #
#   Opcional:   valgrind (para chequear leaks), checker/checker_linux      #
#               si lo tienes en el mismo directorio (se usará también).    #
#                                                                             #
###############################################################################

set -u

# ---------------------------------------------------------------------------
# Configuración
# ---------------------------------------------------------------------------
PS_DIR="${PS_DIR:-.}"
PROGRAM="$PS_DIR/push_swap"
QUICK=0
DO_LEAKS=1

for arg in "$@"; do
	case "$arg" in
		--quick) QUICK=1 ;;
		--no-leaks) DO_LEAKS=0 ;;
		-h|--help)
			echo "Uso: $0 [--quick] [--no-leaks]"
			exit 0
			;;
	esac
done

RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
CYAN='\033[0;36m'
BOLD='\033[1m'
NC='\033[0m'

PASS=0
FAIL=0
WARN=0

TMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TMP_DIR"' EXIT

# ---------------------------------------------------------------------------
# Helpers de output
# ---------------------------------------------------------------------------
section() {
	echo ""
	echo -e "${BOLD}${BLUE}== $1 ==${NC}"
}

ok() {
	PASS=$((PASS + 1))
	echo -e "  ${GREEN}[OK]${NC} $1"
}

ko() {
	FAIL=$((FAIL + 1))
	echo -e "  ${RED}[KO]${NC} $1"
}

warn() {
	WARN=$((WARN + 1))
	echo -e "  ${YELLOW}[!!]${NC} $1"
}

info() {
	echo -e "  ${CYAN}[--]${NC} $1"
}

# ---------------------------------------------------------------------------
# Comprobaciones previas
# ---------------------------------------------------------------------------
if ! command -v python3 >/dev/null 2>&1; then
	echo -e "${RED}python3 no está instalado. Es necesario para validar las operaciones.${NC}"
	exit 1
fi

section "Compilación"

if [ ! -f "$PS_DIR/Makefile" ]; then
	ko "No se encuentra Makefile en $PS_DIR"
	exit 1
fi

make -C "$PS_DIR" > "$TMP_DIR/make.log" 2>&1
if [ $? -eq 0 ] && [ -f "$PROGRAM" ]; then
	ok "make compila sin errores y genera push_swap"
else
	ko "make ha fallado o no se genera push_swap (ver $TMP_DIR/make.log)"
	cat "$TMP_DIR/make.log"
	exit 1
fi

# Recompilación sin cambios: no debe recompilar nada (norma: no relink innecesario)
make -C "$PS_DIR" > "$TMP_DIR/make2.log" 2>&1
if grep -qiE "cc |clang |gcc " "$TMP_DIR/make2.log"; then
	warn "make vuelve a compilar sin cambios (revisa las dependencias del Makefile)"
else
	ok "make no recompila si no hay cambios"
fi

# make fclean / make re
if grep -qE "^fclean:" "$PS_DIR/Makefile"; then
	make -C "$PS_DIR" fclean > /dev/null 2>&1
	if [ -f "$PROGRAM" ]; then
		ko "make fclean no elimina push_swap"
	else
		ok "make fclean elimina el binario"
	fi
	make -C "$PS_DIR" > "$TMP_DIR/make3.log" 2>&1
	[ -f "$PROGRAM" ] && ok "make vuelve a generar push_swap tras fclean" || ko "no se regenera push_swap tras fclean"
else
	warn "No hay regla 'fclean' en el Makefile"
fi

if [ ! -f "$PROGRAM" ]; then
	echo -e "${RED}push_swap no existe, abortando.${NC}"
	exit 1
fi

# ---------------------------------------------------------------------------
# Validador de operaciones (python) — simula las dos pilas y comprueba
# que el resultado final está ordenado, sin usar 'checker'
# ---------------------------------------------------------------------------
cat > "$TMP_DIR/validate.py" << 'PYEOF'
import sys

VALID_OPS = {"sa","sb","ss","pa","pb","ra","rb","rr","rra","rrb","rrr"}

def main():
	args = sys.argv[1:]
	a = [int(x) for x in args]
	b = []
	ops = [l.strip() for l in sys.stdin.read().split("\n") if l.strip() != ""]

	for op in ops:
		if op not in VALID_OPS:
			print("INVALID_OP:%s" % op)
			sys.exit(1)
		if op == "sa":
			if len(a) >= 2:
				a[0], a[1] = a[1], a[0]
		elif op == "sb":
			if len(b) >= 2:
				b[0], b[1] = b[1], b[0]
		elif op == "ss":
			if len(a) >= 2:
				a[0], a[1] = a[1], a[0]
			if len(b) >= 2:
				b[0], b[1] = b[1], b[0]
		elif op == "pa":
			if b:
				a.insert(0, b.pop(0))
		elif op == "pb":
			if a:
				b.insert(0, a.pop(0))
		elif op == "ra":
			if a:
				a.append(a.pop(0))
		elif op == "rb":
			if b:
				b.append(b.pop(0))
		elif op == "rr":
			if a:
				a.append(a.pop(0))
			if b:
				b.append(b.pop(0))
		elif op == "rra":
			if a:
				a.insert(0, a.pop())
		elif op == "rrb":
			if b:
				b.insert(0, b.pop())
		elif op == "rrr":
			if a:
				a.insert(0, a.pop())
			if b:
				b.insert(0, b.pop())

	sorted_ok = a == sorted(a)
	b_empty = len(b) == 0
	if sorted_ok and b_empty:
		print("VALID:%d" % len(ops))
		sys.exit(0)
	else:
		print("SORT_FAIL sorted=%s b_empty=%s len_a=%d len_b=%d" % (sorted_ok, b_empty, len(a), len(b)))
		sys.exit(2)

if __name__ == "__main__":
	main()
PYEOF

# validate <op_count_out_var> <args...>  -- lee operaciones de stdin
validate_ops() {
	python3 "$TMP_DIR/validate.py" "$@"
}

# Genera N números aleatorios sin repetir, en rango razonable
gen_random() {
	local n="$1"
	python3 - "$n" << 'PYEOF'
import random, sys
n = int(sys.argv[1])
nums = random.sample(range(-100000, 100000), n)
print(" ".join(str(x) for x in nums))
PYEOF
}

# ---------------------------------------------------------------------------
# Tests de manejo de errores / casos límite
# ---------------------------------------------------------------------------
section "Argumentos y manejo de errores"

run_error_case() {
	local desc="$1"; shift
	local out
	out=$("$PROGRAM" "$@" 2>&1)
	if echo "$out" | grep -qix "Error"; then
		ok "$desc -> imprime 'Error'"
	else
		ko "$desc -> NO imprime 'Error' (salida: '$out')"
	fi
}

run_error_case "Argumento no numérico" "1" "2" "abc"
run_error_case "Argumento con letras mezcladas" "12a3"
run_error_case "Números duplicados" "1" "2" "2" "3"
run_error_case "Overflow (> INT_MAX)" "1" "2" "99999999999"
run_error_case "Underflow (< INT_MIN)" "1" "2" "-99999999999"
run_error_case "Solo signo" "1" "2" "-"
run_error_case "Vacío entre espacios (string única)" "1 2 2 3"
run_error_case "Duplicado con distinto formato: '5' y '+5'" "3" "5" "+5"
run_error_case "Duplicado con ceros a la izquierda: '5' y '05'" "3" "5" "05"
run_error_case "Solo un '+'" "1" "2" "+"
run_error_case "Doble signo '--5'" "1" "2" "--5"
run_error_case "Doble signo '++5'" "1" "2" "++5"

# Caso: un solo argumento vacío ""
out=$("$PROGRAM" "" 2>&1)
if [ -z "$out" ] || echo "$out" | grep -qix "Error"; then
	ok "Argumento vacío \"\" -> no output o Error (aceptable)"
else
	warn "Argumento vacío \"\" -> salida inesperada: '$out'"
fi

# Sin argumentos: no debe imprimir nada
out=$("$PROGRAM" 2>&1)
if [ -z "$out" ]; then
	ok "Sin argumentos -> no imprime nada"
else
	ko "Sin argumentos -> imprime algo: '$out'"
fi

# Un solo número: ya ordenado, sin operaciones
out=$("$PROGRAM" 42 2>&1)
if [ -z "$out" ]; then
	ok "Un solo número -> no imprime operaciones"
else
	ko "Un solo número -> imprime algo: '$out'"
fi

# Lista ya ordenada: no debe hacer operaciones (o el mínimo razonable)
out=$("$PROGRAM" 1 2 3 4 5 2>&1)
if [ -z "$out" ]; then
	ok "Lista ya ordenada -> no imprime operaciones"
else
	warn "Lista ya ordenada -> imprime operaciones ('$out'), revisa si es necesario"
fi

# Comprobar exit code en error (no exigido por norma pero buena práctica)
"$PROGRAM" 1 1 > /dev/null 2>&1
if [ $? -ne 0 ]; then
	ok "Exit code != 0 en caso de error"
else
	warn "Exit code == 0 en caso de error (no obligatorio, pero recomendable)"
fi

# ---------------------------------------------------------------------------
# Tests de crash / robustez
# ---------------------------------------------------------------------------
section "Robustez (no debe crashear)"

check_no_crash() {
	local desc="$1"; shift
	"$PROGRAM" "$@" > /dev/null 2>&1
	local code=$?
	if [ $code -eq 139 ] || [ $code -eq 134 ] || [ $code -eq 136 ]; then
		ko "$desc -> CRASH (signal, exit code $code)"
	else
		ok "$desc -> no crashea (exit $code)"
	fi
}

check_no_crash "INT_MAX / INT_MIN exactos" 2147483647 -2147483648 0
check_no_crash "Muchos espacios y tabs" "  1	2   3  "
check_no_crash "Un solo carácter raro" "@"
check_no_crash "Cadena vacía múltiple" "" "" ""
check_no_crash "Números negativos" -5 -10 -3 -1 -100

# ---------------------------------------------------------------------------
# Tests de parsing válido: cosas que NO deberían dar error
# ---------------------------------------------------------------------------
section "Parsing de casos válidos (NO deben dar Error)"

test_valid_parsing() {
	local desc="$1"; shift
	local real_args=("$@")
	# El último argumento de la llamada es una lista de números "reales"
	# separados por espacio que se usa para validar el resultado.
	local expected="${real_args[-1]}"
	unset 'real_args[-1]'
	local out
	out=$("$PROGRAM" "${real_args[@]}" 2>/dev/null)
	if echo "$out" | grep -qix "Error"; then
		ko "$desc -> imprime 'Error' pero el input es válido"
		return
	fi
	local result
	result=$(echo "$out" | validate_ops $expected)
	if echo "$result" | grep -q "^VALID:"; then
		ok "$desc -> se interpreta y ordena correctamente"
	else
		ko "$desc -> NO da error, pero el resultado no es correcto: $result"
	fi
}

# Un solo argumento con varios números separados por espacios/tabs de más
test_valid_parsing "String única con espacios de más ('   1    2   3   ')" "   1    2   3   " "1 2 3"

# Números con '+' explícito (sin duplicados)
test_valid_parsing "Signo '+' explícito ('+3 +1 +2')" "+3" "+1" "+2" "3 1 2"

# Ceros a la izquierda sin duplicados
test_valid_parsing "Ceros a la izquierda ('007 003 001')" "007" "003" "001" "7 3 1"

# Mismo input pasado como argumentos separados vs como una sola string
out_multi=$("$PROGRAM" 3 1 2 2>/dev/null)
out_single=$("$PROGRAM" "3 1 2" 2>/dev/null)
res_multi=$(echo "$out_multi" | validate_ops 3 1 2)
res_single=$(echo "$out_single" | validate_ops 3 1 2)
if echo "$res_multi" | grep -q "^VALID:" && echo "$res_single" | grep -q "^VALID:"; then
	ok "Args separados ('3' '1' '2') y string única ('3 1 2') funcionan igual"
else
	ko "Args separados vs string única -> multi:$res_multi | single:$res_single"
fi

# ---------------------------------------------------------------------------
# Tests de corrección (ordenación real) con distintos tamaños
# ---------------------------------------------------------------------------
section "Corrección del ordenamiento"

test_sort_case() {
	local desc="$1"; shift
	local nums=("$@")
	local out
	out=$("$PROGRAM" "${nums[@]}" 2>/dev/null)
	local result
	result=$(echo "$out" | validate_ops "${nums[@]}")
	if echo "$result" | grep -q "^VALID:"; then
		local n_ops
		n_ops=$(echo "$result" | cut -d':' -f2)
		ok "$desc -> ordenado correctamente ($n_ops operaciones)"
	else
		ko "$desc -> FALLO: $result"
	fi
}

test_sort_case "3 elementos" 2 1 3
test_sort_case "5 elementos" 5 4 3 2 1
test_sort_case "Con negativos" -5 3 -100 42 0 -1
test_sort_case "2 elementos desordenados" 5 1

# Casos aleatorios repetidos para varios tamaños
section "Tests aleatorios (corrección + nº de operaciones)"

random_stress() {
	local size="$1"
	local repeats="$2"
	local max_ops_ref="$3"
	local i
	local worst=0
	local best=999999999
	local total=0
	local failures=0

	for i in $(seq 1 "$repeats"); do
		local nums
		nums=$(gen_random "$size")
		local out
		out=$("$PROGRAM" $nums 2>/dev/null)
		local result
		result=$(echo "$out" | validate_ops $nums)
		if echo "$result" | grep -q "^VALID:"; then
			local n_ops
			n_ops=$(echo "$result" | cut -d':' -f2)
			total=$((total + n_ops))
			[ "$n_ops" -gt "$worst" ] && worst=$n_ops
			[ "$n_ops" -lt "$best" ] && best=$n_ops
		else
			failures=$((failures + 1))
			echo "$nums" > "$TMP_DIR/fail_${size}_${i}.txt"
		fi
	done

	local avg=$((total / repeats))
	if [ "$failures" -eq 0 ]; then
		ok "N=$size ($repeats runs) -> todo ordenado. min=$best avg=$avg max=$worst (referencia: <$max_ops_ref)"
		if [ -n "$max_ops_ref" ] && [ "$max_ops_ref" != "0" ] && [ "$avg" -gt "$max_ops_ref" ]; then
			warn "N=$size -> la media de operaciones ($avg) supera la referencia orientativa ($max_ops_ref)"
		fi
	else
		ko "N=$size -> $failures/$repeats fallos de ordenación (inputs guardados en $TMP_DIR/fail_${size}_*.txt)"
	fi
}

random_stress 3 20 ""
random_stress 5 20 ""
random_stress 100 10 700
random_stress 500 5 5500

if [ "$QUICK" -eq 0 ]; then
	random_stress 1000 3 11000
	random_stress 3000 2 ""
	random_stress 5000 1 ""
else
	info "Modo --quick: saltando tests de 1000/3000/5000 elementos"
fi

# ---------------------------------------------------------------------------
# checker externo, si existe (checker / checker_linux / checker_Linux)
# ---------------------------------------------------------------------------
section "checker externo (si está disponible)"

CHECKER=""
for c in "$PS_DIR/checker" "$PS_DIR/checker_linux" "$PS_DIR/checker_Linux" "$PS_DIR/checker_mac"; do
	if [ -x "$c" ]; then
		CHECKER="$c"
		break
	fi
done

if [ -n "$CHECKER" ]; then
	nums=$(gen_random 100)
	out=$("$PROGRAM" $nums 2>/dev/null)
	res=$(echo "$out" | "$CHECKER" $nums)
	if [ "$res" = "OK" ]; then
		ok "checker externo confirma OK para 100 elementos"
	else
		ko "checker externo dice: $res"
	fi
else
	info "No se ha encontrado un binario 'checker' junto a push_swap, se usa solo el validador interno"
fi

# ---------------------------------------------------------------------------
# Tiempo de ejecución (rendimiento aproximado)
# ---------------------------------------------------------------------------
section "Rendimiento (tiempo de ejecución)"

time_case() {
	local size="$1"
	local nums
	nums=$(gen_random "$size")
	local start end
	start=$(date +%s%N)
	"$PROGRAM" $nums > /dev/null 2>&1
	end=$(date +%s%N)
	local ms=$(( (end - start) / 1000000 ))
	if [ "$ms" -lt 3000 ]; then
		ok "N=$size -> ${ms}ms"
	else
		warn "N=$size -> ${ms}ms (bastante lento)"
	fi
}

time_case 500
if [ "$QUICK" -eq 0 ]; then
	time_case 5000
fi

# ---------------------------------------------------------------------------
# Memory leaks con valgrind (si está instalado)
# ---------------------------------------------------------------------------
if [ "$DO_LEAKS" -eq 1 ]; then
	section "Memory leaks (valgrind)"
	if command -v valgrind >/dev/null 2>&1; then
		nums=$(gen_random 50)
		valgrind --leak-check=full --error-exitcode=42 \
			"$PROGRAM" $nums > /dev/null 2> "$TMP_DIR/valgrind_ok.log"
		if [ $? -eq 42 ]; then
			ko "Leaks detectados en caso normal (ver $TMP_DIR/valgrind_ok.log)"
		else
			ok "Sin leaks en caso normal (100 elementos aleatorios)"
		fi

		valgrind --leak-check=full --error-exitcode=42 \
			"$PROGRAM" 1 1 2 abc > /dev/null 2> "$TMP_DIR/valgrind_err.log"
		if [ $? -eq 42 ]; then
			ko "Leaks detectados en caso de error (ver $TMP_DIR/valgrind_err.log)"
		else
			ok "Sin leaks en caso de error"
		fi

		valgrind --leak-check=full --error-exitcode=42 \
			"$PROGRAM" > /dev/null 2> "$TMP_DIR/valgrind_noargs.log"
		if [ $? -eq 42 ]; then
			ko "Leaks detectados sin argumentos (ver $TMP_DIR/valgrind_noargs.log)"
		else
			ok "Sin leaks sin argumentos"
		fi
	else
		warn "valgrind no está instalado, se salta el chequeo de leaks"
	fi
else
	info "Chequeo de leaks desactivado (--no-leaks)"
fi

# ---------------------------------------------------------------------------
# Resumen
# ---------------------------------------------------------------------------
section "Resumen"
TOTAL=$((PASS + FAIL))
echo -e "  ${GREEN}Pasados: $PASS${NC}"
echo -e "  ${RED}Fallidos: $FAIL${NC}"
echo -e "  ${YELLOW}Avisos:  $WARN${NC}"
echo ""
if [ "$FAIL" -eq 0 ]; then
	echo -e "${BOLD}${GREEN}Todos los tests críticos han pasado. 🎉${NC}"
	exit 0
else
	echo -e "${BOLD}${RED}Hay $FAIL test(s) fallidos, revisa el detalle arriba.${NC}"
	exit 1
fi
