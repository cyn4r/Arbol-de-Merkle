#ifndef MERKLE_H
#define MERKLE_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/*
@brief Estructura sugerida en el enunciado
*/
typedef struct MerkleNode{
    char* hash;
    struct MerkleNode* left;
    struct MerkleNode* right;
} MerkleNode;


typedef struct{
    MerkleNode* root;
    char** leaves;
    size_t num_leaves;
    MerkleNode*** levels;
    size_t height;
}MerkleTree;

typedef struct{
    char* hash;
    int is_left;
} ProofStep;

typedef struct{
    ProofStep* steps;
    size_t length;
}MerkleProof;

/*
@brief Prototipos de funcion
*/
char* hashData(const char* data);

MerkleTree* createMerkleTree(char** data, size_t count);
char* merkleTreeRoot(MerkleTree* tree);
MerkleProof* merkleTreeProof(MerkleTree* tree, size_t index);

bool verify_proof(const char* leaf_hash, MerkleProof* proof, const char* root);
void merkle_tree_free(MerkleTree* tree);
void merkle_proof_free(MerkleProof* proof);

#endif

