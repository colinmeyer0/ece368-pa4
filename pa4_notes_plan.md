# Info
- construct BST based on sequence of insert and delete operations
#### Bit Fields
- accessed the same (`nd->balance`)
- cannot get the address
- **Writing (reading) values from (to) bitfields to (from) file:**
	- writing - must first assign value to `int`, then write to file
	- reading - read to `int`, then assign

## Tree Structure
- duplicate keys allowed
- `key` and `balance`:
	- bit fields to store values
	- `key` - 29 bits to store signed value
	- `balance` - 3 bit signed balance of tree (from -2 to 2)

## Operations
#### Insertion
- if node with same key encountered, go left
#### Deletion
- if key isn't found, do nothing
- if deleted node has two children, replace with immediate predecessor

---
# Files
#### Tnode Struct `hbt.h`
- do not modify
- don't need to submit
- **no other user defined structures are allowed** in other files
#### main
- Should return `EXIT_FAILURE` if arg count is wrong or options are invalid
- **Options:**
	- `-b` - building a height-balanced BST based on operations in input file
	- `-e` - evaluate tree specified in input file (same format as output from `-b` tree)
- **Return values:**
	- input file cannot be opened - print -1 to stdout and return `EXIT_FAILURE`
	- input file format issue or memory failure - write tree that has been constructed so far, print 0 to stdout, and return `EXIT_FAILURE`
	- no failures - print 1 to stdout and return `EXIT_SUCCESS`
- stdout format - `"%d\n"`

## `-b` Files
#### Input File
- binary format
- element size - `sizeof(int) + sizeof(char)`
- file size - `n * size`
- `int` - key
	- guaranteed to be in range `HBT_MIN` and `HBT_MAX`
- `char` - operation
	- `'i'` - insertion
	- `'d'` - deletion
#### Output File
- binary format
- pre-order traversal of constructed BST
- element size - `sizeof(int) + sizeof(char)`
- `int` - key
- `char` - types of branches
	- bit 0 (LSB) - right child branch (1 if non-null)
	- bit 1 - left branch (1 if non-null)
	- higher bits (2-MSB) - always 0

## `-e` Files
#### Input File
- binary format
- pre-order traversal of constructed BST
- element size - `sizeof(int) + sizeof(char)`
- `int` - key
- `char` - types of branches
	- bit 0 (LSB) - right child branch (1 if non-null)
	- bit 1 - left branch (1 if non-null)
	- higher bits (2-MSB) - always 0
#### stdout Output
- format - `"%d,%d,%d\n"`
	- first - validity of input file (-1: cannot be opened, 0: incorrect format, 1: correct format)
	- second - whether tree is BST (1: BST, 0: not a BST)
	- third - whether tree is height-balanced (1: height-balanced, 0: not)
	- second and third aren't meaningful if invalid tree
- return `EXIT_FAILURE` if input file isn't valid (first integer = 1)

## Example Files
- `ops0-3.b` (operations inputs):
	- `ops0.b` - 10 insertions (tree shown in pdf)
	- `ops1.b` and `ops2.b` - same 10 insertions but delete key 2 (ops1: after inserting 2, ops2: before inserting 2)
	- `ops3.b` - insertion and deletion of duplicate keys
- `tree0-3.b` - corresponding output files for `ops0-3.b`
	- `tree2.b` and `tree0.b` are the same (since delete operation in `ops2.b` doesn't do anything)
- `validtree0.b` and `invalidtree1-2.b` (invalid height-balanced BSTs):
	- `validtree0.b` - not a BST nor height-balanced tree (output: `1,0,0`)
	- `invalidtree1.b` - not a BST, but is height-balanced (output: `1,0,1`)
	- `invalidtree2.b` - BST, but not height-balanced (output: `1,1,0`)
- `.txt` files: equivalent (readable) versions of files
	- `tree*.txt` - 0: node has no children, 1: right, 2: left, 3: left and right

## Recommendations
- [ ] write program that converts from `tree0.b` to `tree0.txt` and a program that allows you to convert from `ops0.b` to `ops0.txt` (can be same program according to pdf)
- **Evaluation:**
	- implement first so I can use it to test the construction part
	- 2 components: BST and height-balance - write them seperately
- **Construction:**
	- can be implemented recursively
		- When a recursive function is completely executed on a given tree, should be new tree be height-balanced at the end of the recursive function?
		- How do you inform the parent node whether there is a change in height?
	- insertion routine (write first)
		- implement without rotations first
		- add rotations after (write rotation operations as functions)
	- deletion routine
		- keep height-balancing part isolated (make it so that you could comment it out and deletion would still work)
		- write a different recursive function that the deletion function calls for replacing immediate predecessor (node has 2 children)

---
# To Do
- [x] write main function
	- [x] check args
	- [x] handle options
- [ ] write IO file
- [ ] write program that converts from `tree0.b` to `tree0.txt` and a program that allows you to convert from `ops0.b` to `ops0.txt` (can be same program according to pdf)
- [ ] evaluation component
	- [ ] figure out algorithm
	- [ ] BST evaluation
	- [ ] height-balance evaluation
- [ ] construction component
	- [ ] figure out algorithm (consider recommendations)
	- [ ] insertion routine
		- [ ] just insertion
		- [ ] add rotations
	- [ ] deletion routine
		- [ ] just deletion
		- [ ] 2 children replacing immediate predecessor (see recommendations)
		- [ ] add height-balancing