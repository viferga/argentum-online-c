#ifndef SYSTEM_DATATYPES_BINARYTREE_H
#define SYSTEM_DATATYPES_BINARYTREE_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>
#include <System/DataTypes/Operator.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define	BINARY_TREE_SEARCH_ABORT	0x00
#define	BINARY_TREE_SEARCH_CONTINUE 0x01

typedef uint32 search_type;
typedef search_type(*BinaryTreeSearch)(void*, uint32);

////////////////////////////////////////////////////////////
// Data structure
////////////////////////////////////////////////////////////
struct BinaryTreeNode
{
	struct BinaryTreeNode * Left;
	struct BinaryTreeNode * Right;
	struct BinaryTreeNode * Parent;
	void				  * Data;
};

struct BinaryTree
{
	struct BinaryTreeNode * Root;
	uint32					Size;
	
	uint32					RightDepth;
	uint32					RightElemCount;
	uint32					RightLeafCount;

	uint32					LeftDepth;
	uint32					LeftElemCount;
	uint32					LeftLeafCount;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

bool BinaryTreeCreate(struct BinaryTree * Tree);
void BinaryTreeDestroy(struct BinaryTree * Tree);

void BinaryTreeAdd(struct BinaryTree * Tree, struct BinaryTreeNode * Node, CompareCallback CompareFunc);
void BinaryTreeRemove(struct BinaryTree * Tree, struct BinaryTreeNode * Node, CompareCallback CompareFunc);

bool BinaryTreeIsMember(struct BinaryTree * Tree, struct BinaryTreeNode * Node); 

void * BinaryTreeCloset(struct BinaryTree * Tree, uint32 Size, BinaryTreeSearch SearchFunc, CompareCallback CompareFunc);
void * BinaryTreeBigger(struct BinaryTree * Tree, uint32 Size, BinaryTreeSearch SearchFunc, CompareCallback CompareFunc);

#endif // SYSTEM_DATATYPES_BINARYTREE_H