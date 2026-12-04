set terminal pngcairo size 1200,800
set output "graficas/uniforme_sorted.png"

set title "Busqueda en diccionarios ordenados - Distribucion uniforme"
set xlabel "Tamano del diccionario"
set ylabel "Tiempo de ejecucion (segundos)"

set grid
set key left top
set logscale y

# Ajuste lineal para busqueda lineal
f(x) = a*x + b
a = 1e-11
b = 1e-8

# Ajuste logaritmico para busqueda binaria
g(x) = c*log(x) + d
c = 1e-9
d = 1e-9

# Ajuste lineal para busqueda autoorganizada
h(x) = e*x + k
e = 1e-11
k = 1e-8

fit f(x) "datos/uniform_sorted_linear.log" using 1:3 via a,b
fit g(x) "datos/uniform_sorted_binary.log" using 1:3 via c,d
fit h(x) "datos/uniform_sorted_auto.log" using 1:3 via e,k

plot \
"datos/uniform_sorted_linear.log" using 1:3 with linespoints title "Lineal - datos", \
f(x) with lines title "Lineal - ajuste", \
"datos/uniform_sorted_binary.log" using 1:3 with linespoints title "Binaria - datos", \
g(x) with lines title "Binaria - ajuste", \
"datos/uniform_sorted_auto.log" using 1:3 with linespoints title "Autoorganizada - datos", \
h(x) with lines title "Autoorganizada - ajuste"

unset output