#include "merkle.h"

/*
@brief Funcion provista en el enunciado
*/

char *hashData(const char *data)
{
    uint64_t hash = 14695981039346656037ULL;
    for (const unsigned char *p = (const unsigned char *)data; *p; p++)
    {
        hash ^= *p;
        hash *= 1099511628211ULL;
    }

    char *result = (char *)malloc(17 * sizeof(char));
    if (!result)
        return NULL;
    snprintf(result, 17, "%016lx", hash);
    return result;
}

// Reserva de memoria
static MerkleNode *createNode(char *hash)
{
    MerkleNode *node = (MerkleNode *)malloc(sizeof(MerkleNode));
    if (!node)
        return NULL;
    node->hash = hash;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Construcción del arbol de Merkle
MerkleTree *createMerkleTree(char **data, size_t count)
{
    if (data == NULL && count > 0)
    {
        return NULL;
    }

    MerkleTree *tree = (MerkleTree *)malloc(sizeof(MerkleTree));

    if (!tree)
    {
        return NULL;
    }

    /*
    @brief Caso borde: Lista vacía
    */
    if (count == 0)
    {
        char *nullHash = (char *)malloc(17 * sizeof(char));
        if (!nullHash)
        {
            free(tree);
            return NULL;
        }
        strcpy(nullHash, "0000000000000000");

        tree->root = createNode(nullHash);
        tree->num_leaves = 0;
        tree->height = 0;
        tree->leaves = NULL;
        tree->levels = (MerkleNode ***)calloc(1, sizeof(MerkleNode **));
        if (!tree->levels)
        {
            free(nullHash);
            free(tree);
            return NULL;
        }
        tree->levels[0] = (MerkleNode **)calloc(1, sizeof(MerkleNode *));
        if (!tree->levels[0])
        {
            free(tree->levels);
            free(nullHash);
            free(tree);
            return NULL;
        }
        tree->levels[0][0] = tree->root;
        return tree;
    }

    tree->num_leaves = count;
    tree->leaves = (char **)malloc(count * sizeof(char *));
    if (!tree->leaves)
    {
        free(tree);
        return NULL;
    }

    /*
    @brief Hashear hojas
    */
    MerkleNode **currentLevel = (MerkleNode **)malloc(count * sizeof(MerkleNode *));
    if (!currentLevel)
    {
        free(tree->leaves);
        free(tree);
        return NULL;
    }

    for (size_t i = 0; i < count; i++)
    {
        char *hash = hashData(data[i]);
        if (!hash)
        {
            free(currentLevel);
            free(tree->leaves);
            free(tree);
            return NULL;
        }
        currentLevel[i] = createNode(hash);
        if (!currentLevel[i])
        {
            free(hash);
            free(currentLevel);
            free(tree->leaves);
            free(tree);
            return NULL;
        }

        // Se guarda una copia del hash de la hoja original
        tree->leaves[i] = (char *)malloc(17 * sizeof(char));
        if (!tree->leaves[i])
        {
            free(currentLevel);
            free(tree->leaves);
            free(tree);
            return NULL;
        }
        strcpy(tree->leaves[i], hash);
    }

    size_t levelCount = count;
    size_t height = 0;

    /*
    @brief Almacenar matriz de niveles
    */
    size_t capacityLevels = 1;
    size_t nodesAtLevel = count;
    while (nodesAtLevel > 1)
    {
        nodesAtLevel = (nodesAtLevel + 1) / 2;
        capacityLevels++;
    }

    tree->levels = (MerkleNode ***)calloc(capacityLevels, sizeof(MerkleNode **));
    if (!tree->levels)
    {
        free(currentLevel);
        free(tree->leaves);
        free(tree);
        return NULL;
    }
    tree->levels[height] = currentLevel;

    while (levelCount > 1)
    {
        size_t nextCount = (levelCount + 1) / 2;
        MerkleNode **nextLevel = (MerkleNode **)malloc(nextCount * sizeof(MerkleNode *));
        if (!nextLevel)
        {
            free(tree->levels);
            free(currentLevel);
            free(tree->leaves);
            free(tree);
            return NULL;
        }

        size_t index = 0;
        for (size_t i = 0; i < levelCount; i += 2)
        {
            MerkleNode *left = currentLevel[i];
            MerkleNode *right = NULL;

            // Caso borde: Elemento impar en el nivel
            if (i + 1 < levelCount)
            {
                right = currentLevel[i + 1];
            }
            else
            {
                char *duplicatedHash = (char *)malloc(17 * sizeof(char));
                if (!duplicatedHash)
                {
                    free(nextLevel);
                    free(tree->levels);
                    free(currentLevel);
                    free(tree->leaves);
                    free(tree);
                    return NULL;
                }
                strcpy(duplicatedHash, left->hash);
                right = createNode(duplicatedHash);
            }

            char concat[33];
            snprintf(concat, sizeof(concat), "%s%s", left->hash, right->hash);

            char *parentHash = hashData(concat);
            MerkleNode *parent = createNode(parentHash);
            if (!parentHash || !parent)
            {
                free(parentHash);
                free(nextLevel);
                free(tree->levels);
                free(currentLevel);
                free(tree->leaves);
                free(tree);
                return NULL;
            }
            parent->left = left;
            parent->right = right;

            nextLevel[index++] = parent;
        }

        currentLevel = nextLevel;
        levelCount = nextCount;
        height++;
        tree->levels[height] = currentLevel;
    }

    tree->root = currentLevel[0];
    tree->height = height;
    return tree;
}

// Obtener raiz del arbol
char *merkleTreeRoot(MerkleTree *tree)
{
    if (!tree || !tree->root || !tree->root->hash)
    {
        return NULL;
    }

    char *rootCopy = (char *)malloc(17 * sizeof(char));

    if (rootCopy)
    {
        strcpy(rootCopy, tree->root->hash);
    }

    return rootCopy;
}

//Prueba de Merkle

MerkleProof* merkleTreeProof(MerkleTree* tree, size_t index){
    
    //caso borde: indice fuera de rango
    if(!tree || index >= tree->num_leaves){
        return NULL;
    }

    MerkleProof* proof = (MerkleProof*) malloc(sizeof(MerkleProof));
    if(!proof){
        return NULL;
    }

    proof->length = tree->height;
    proof->steps = (ProofStep*) malloc(tree->height * sizeof(ProofStep));
    if (tree->height > 0 && !proof->steps)
    {
        free(proof);
        return NULL;
    }

    size_t currentIndex = index;
    size_t levelCount = tree->num_leaves;

    for(size_t level = 0; level < tree->height; level ++){
        size_t siblingIndex;
        int isLeft;

        if (currentIndex % 2 == 0){
            siblingIndex = currentIndex +1;
            isLeft = 0;
        }
        else{
            siblingIndex = currentIndex -1;
            isLeft = 1;
        }

        if (siblingIndex >= levelCount)
        {
            siblingIndex = currentIndex;
        }

        MerkleNode* siblingNode = tree->levels[level][siblingIndex];

        proof->steps[level].hash = (char*) malloc(17 * sizeof(char));
        if (!proof->steps[level].hash)
        {
            free(proof->steps);
            free(proof);
            return NULL;
        }
        strcpy(proof->steps[level].hash, siblingNode->hash);
        proof->steps[level].is_left = isLeft;
        currentIndex /= 2;
        levelCount = (levelCount + 1) / 2;
    }
    return proof;
}

/* Modulo B*/

bool verify_proof(const char* leaf_hash, MerkleProof* proof, const char* root) {
    if (leaf_hash == NULL || proof == NULL || root == NULL) {
        return false;
    }

    char* current = malloc(strlen(leaf_hash) + 1);
    if (current == NULL) {
        return false;
    }
    strcpy(current, leaf_hash);

    for (size_t i = 0; i < proof->length; i++) {
        const char* sibling = proof->steps[i].hash;
        if (sibling == NULL) {
            free(current);
            return false;
        }

        char* combined = malloc(strlen(current) + strlen(sibling) + 1);
        if (combined == NULL) {
            free(current);
            return false;
        }

        if (proof->steps[i].is_left) {
            strcpy(combined, sibling);
            strcat(combined, current);
        } else {
            strcpy(combined, current);
            strcat(combined, sibling);
        }

        char* next_hash = hashData(combined);
        free(combined);
        free(current);

        if (next_hash == NULL) {
            return false;
        }
        current = next_hash;
    }

    bool is_valid = (strcmp(current, root) == 0);
    free(current);

    return is_valid;
}

// Función auxiliar privada para liberar nodos en post-orden
static void free_nodes_recursive(MerkleNode* node) {
    if (node == NULL) {
        return;
    }

    free_nodes_recursive(node->left);
    free_nodes_recursive(node->right);

    free(node->hash);
    free(node);
}

void merkle_tree_free(MerkleTree* tree) {
    if (tree == NULL) {
        return;
    }

    // 1. Liberar todos los nodos del árbol y sus strings hash
    free_nodes_recursive(tree->root);

    // 2. Liberar el arreglo de copias de hashes de hojas
    if (tree->leaves != NULL) {
        for (size_t i = 0; i < tree->num_leaves; i++) {
            free(tree->leaves[i]);
        }
        free(tree->leaves);
    }

    // 3. Liberar la matriz de niveles (solo los contenedores de punteros, NO los nodos)
    if (tree->levels != NULL) {
        for (size_t i = 0; i <= tree->height; i++) {
            free(tree->levels[i]);
        }
        free(tree->levels);
    }

    // 4. Liberar la estructura principal del árbol
    free(tree);
}

void merkle_proof_free(MerkleProof* proof) {
    if (proof == NULL) {
        return;
    }

    if (proof->steps != NULL) {
        for (size_t i = 0; i < proof->length; i++) {
            free(proof->steps[i].hash);
        }
        free(proof->steps);
    }

    free(proof);
}

