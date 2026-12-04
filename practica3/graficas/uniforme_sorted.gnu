set terminal pngcairo size 1200,800
set output "graficas/uniforme_sorted.png"

set title "Busqueda en diccionarios ordenados - Distribucion uniforme"
set xlabel "Tamano del diccionario"
set ylabel "Tiempo de ejecucion (segundos)"

set grid
set key left top

plot \
"datos/uniform_sorted_linear.log" using 1:3 with linespoints title "Lineal", \
"datos/uniform_sorted_binary.log" using 1:3 with linespoints title "Binaria", \
"datos/uniform_sorted_auto.log" using 1:3 with linespoints title "Autoorganizada"

unset output