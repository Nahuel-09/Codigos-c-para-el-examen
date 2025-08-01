Parte III: Práctica Sistema de Tickets de Soporte (5 Puntos)

Instrucciones: Diseña e implementa la solución ción descrita en C++. La evaluación se basará en los siguientes indicadores agrupados.

1. Clase Ticket: Debe tener al menos los atributos: id (entero), descripcion (string) y prioridad (entero, ej. 3=Alta, 2=Media, 1=Baja). Debe incluir un constructor y un método para mostrar su información.

2. Clase SistemaSoporte:
a. Debe contener una estructura para almacenar los tickets pendientes.
b. Método agregarTicket(): Añade un nuevo ticket a la lista.
c. Método atenderSiguienteTicket(): Busca el ticket con la mayor prioridad (elnúmero de prioridad más bajo), lo muestra, y lo elimina de la lista. 
d. Método verSiguienteTicket(): Muestra la información del próximo ticket a ser atendido (el de may mayor prioridad) pero sin eliminarlo.
e. Funcion main(): Debe manejar el caso en que la lista de tickets esté vacía

3. Función main(): Demuestra el funcionamiento del sistema: crea varios tickets con diferentes prioridades, los agrega al sistema, y los atiende en el orden correcto de prioridad.
Indicadores de Evaluación:
1. (1 pto) Definición de Clases: La clase Ticket está correctamente definida (atributos, constructor, método de mostrar). La clase sistemaSoporte está definida con su estructura de datos interna.
2. (1 pto) Funcionalidad de Agregar: El método agregarTicket () funciona correctamente, añadiendo nuevos tickets a la estructura de datos.
3. (1 pto) Lógica de Atención por Prioridad: El método atenderSiguienteTicket() implementa correctamente la logica para encontrar el ticket de mayor prioridad y eliminarlo de la estructura.
4. (1 pto) Funcionalidad Adicional: El metodo verSiguienteTicket() y manejo de casos cuando la estructura esta vacía funcionan como se espera.
5. Demostración y Correctitud General: La función main() demuestra el flujo completo del sistema (crear, agregar y atender tickets en orden de prioridad). El código es legible, está bien organizado y compila sin errores.