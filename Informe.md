Integrantes: 

    Matias Maranzana y David Dominguez

Responsabilidades:

    Matias Maranzana: Modelo de datos y contrucción 
    David Dominguez: Verificación y memoria.

Declaración de uso de IA:

    Usamos IA (Claude y Copilot) como ayuda para revisar el código, encontrar errores, explicarnos cómo se construye el árbol de Merkle, sugerir funciones y pruebas.
    Para verificar lo que nos dio, compilamos en nuestra computadora con las flags que pide el TP, corrimos las pruebas con make test y revisamos la memoria con make valgrind. Las 11 pruebas pasaron y valgrind no mostró fugas ni errores.


Desiciones de diseño:

    Representación por niveles (MerkleNode***): El arbol almacena una matríz dinámica por nivel (levels contiene las hojas y levels[height] la raíz).
    La función merkleTreeProof accede de forma directa al nodo hermano en cualquier nivel.

    Manejo de nodos duplicados (casos impares): cuando un nivel tiene una cantidad impar de nodos, se duplica el último, como exige el enunciado. La copia es un nodo nuevo con el mismo hash (no se reutiliza el puntero), para evitar una doble liberación de memoria.

    Copia de hashes: merkleTreeRoot y merkleTreeProof retornan copias independientes (implementación de malloc) de los datos requeridos. Otorga la responsabilidad de liberación al llamador y previene la corrupción o liberación accidental de la memoria interna del arbol

Resonsabilidad de funciones y complejidad temporal:

    createMerkleTree: Para n hojas, el árbol binario contiene un total de 2n - 1 nodos. Construir el árbol nivel por nivel procesa cada nodo exactamente una vez.
    Horas utilizadas: 7
        
    merkleTreeRoot: Acceso directo al hash de la raíz almacenado en tree->root y copia de memoria de 17 bytes.
    Horas utilizadas 2

    merkleTreeProof:El número de pasos registrados en la prueba equivale exactamente a la altura del árbol.
    Horas utilizadas: 5

    verify_proof:Procesa secuencialmente los h pasos de la prueba recalculando el hash concatenado en cada nivel.
    Horas utilizadas: 

    merkle_tree_free: Libera de forma recursiva cada uno de los 2n - 1 nodos creados de forma limpia.
    Horas utilizadas: 

Dificultades Encontradas y Soluciones:

    Dificultad 1: Fugas de memoria al concatenar hashes intermedios. Solución: En cada iteración ascendente de la prueba, se liberaron explícitamente los buffers tras calcular el nivel superior.

    Dificultad 2: Preservación de la dirección de concatenación (Izquierda/Derecha).
    Solución: Se incluyó el atributo "isLeft" en "ProofStep". Si "isLeft == 1", el hermano precede al hash actual , manteniendo la sensibilidad al orden exigida por el hashing.
    
Resumen de Pruebas Unitarias:

    Se ejecutaron pruebas unitarias verificadas bajo "valgrind" sin registrar alertas de compilación ni fugas de memoria: 
        Árbol Par: Construcción correcta y raíz hash coincidente.
        Árbol Impar: Verificación de duplicación de nodos en nivel 0 y prueba de inclusión generada correctamente para la hoja aislada.
        Caso Borde Vacío: Retorno de raíz nula "0000000000000000".
        Verificación Negativa: Confirmación de que una prueba de inclusión para T1 es rechazada si se evalúa con la hoja de T2.

