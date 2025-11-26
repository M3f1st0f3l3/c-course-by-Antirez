#include <stdio.h>
#include <stdlib.h>

struct node {
	int val ;
	struct node *left, *right ; //I need to point to the right and left daughter of the node	
};

/* Add a new node. if root is null returns the new root, otherwise it returns the 
 * rootthe root passed by the user in input
 */

struct node *add( struct node *root, int val ){
	struct node *saved_root = root;
	struct node *new = malloc(sizeof(*new)) ;
	// Don't check for malloc, because this is just a trivial example
	
	new->left = new->right = NULL ; //Initializing our node
	new -> val = val;
	if(root == NULL ) return new ;

	while(1){
		if(val > root -> val ){
			if(root->right==NULL) {
				root->right = new ;
				return saved_root ;
			}
			root = root -> right ;
		} else{
			if(root->left==NULL){
				root->left = new ;
				return saved_root ;
			}

			root = root->left ;
			
		}

	}
}

/*
 *The logic is to print first the elements to the left of the tree, which are the lower, and than the elements on the right.
 * */
void print_sorted(struct node *root){
	if(root -> left){
		print_sorted(root->left) ;

	}
	printf("%d\n", root->val);
	if(root->right){
		print_sorted(root->right) ;
	}

}

int main(void){

 	struct node *root = NULL ;
	//I want to add numbers to my tree, which can be null or not
	root = add(root, 10); 
	root = add(root, 5);
	root = add(root, 15);
	root = add(root, -100);

	print_sorted(root);

	//Now I want to navigate the three and prints the element that composes it

	return 0;
}
