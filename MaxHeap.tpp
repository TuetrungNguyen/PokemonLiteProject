#include <iostream>
using namespace std;

/*
 * Asymptotic Case 1 - O(1)
 * */

//Heapsort, meant to sort the heap by creating a new array that stores the
//new values.
template <typename T>
void MaxHeap<T>::heapsort() {
    T * aux;
    aux = new T[n];
    int temp = n;
    HeapSortRec(maxSize - 1, aux);
    n = temp;
    buffer = aux;

//    T * aux;
//    aux = new T[n];
//    HeapSortRec(maxSize - 1, aux);

}

/*
 * Asymptotic Case 1 - O(1)
 *
 * Asymptotic Case 2 - O(n log(n))
 * */

//Recursive portion of the Heap Sort, attempted modification for project.

template <typename T>
void MaxHeap<T>::HeapSortRec(int position, T aux[]){
    //Case 1
	//If the array is at it's last element, copy the element and finish
	if(n == 1){
    	aux[position] = buffer[0];
        cout << "In aux position " << position <<": " << aux[position] << endl;
    	return;
    }

	//Case 2
	//Otherwise, continue to copy the elements and remove the root.
	//Call on itself again with a new position
    else{
        try{
            aux[position] = buffer[0];
            cout << "In aux position " << position <<": " << aux[position] << endl;
            removeRootMax();
        }
        catch (string &text){
            cerr << text << endl;
        }
        HeapSortRec(position - 1, aux);
    }

}

/*
 * Asymptotic Case 1 - O(1)
 *
 * Asymptotic Case 2 - O(1)
 * */

//INSERT FOR THE MIN HEAP
//Takes in the element/value the user wants to insert.
//If theres not enough space, throw a string. Otherwise,
//insert the element and siftUp and increase n value.
template <typename T>
void MaxHeap<T>::insert(const T& k) {
    //Case 1
	if(n == maxSize){
		throw string("Max Size Reached");
	}

	//Case 2
	else{
		buffer[n] = k;
		siftUp(n);
		n++;

	}
}

/*
 * Asymptotic Case 1 - O(1)
 *
 * Asymptotic Case 2 - O(1)
 * */


//INSERT FOR THE MAX HEAP
//Takes in the element/value the user wants to insert.
//If theres not enough space, throw a string. Otherwise,
//insert the element and siftUp and increase n value.
template <typename T>
void MaxHeap<T>::insertMax(const T& k) {
    //Case 1
	if(n == maxSize){
		throw string("Max Size Reached");
	}

	//Case 2
	else{
		buffer[n] = k;
		siftUpMax(n);
		n++;

	}
}

/*
 * Asymptotic Case 1 - O(1)
 * */

//ARRAY INSERT FOR THE MIN HEAP
//Used to insert multiple elements into the array. Parameters are the
//New array you want to copy the values from, and the new size of the array
template <typename T>
void MaxHeap<T>::insert(const T NEW_BUFFER[], const int NEW_MAX_SIZE) {
    if(NEW_MAX_SIZE != maxSize){
        buffer = new T[NEW_MAX_SIZE];
        maxSize = NEW_MAX_SIZE;
    }
    n = NEW_MAX_SIZE;
    insertRec(NEW_BUFFER, 0, ((n/2) - 1));

}

/*
 * Asymptotic Case 1 - O(n)
 *
 * Asymptotic Case 2 - O(n)
 *
 * Asymptotic Case 3 - O(1)
 * */

//ARRAY INSERT FOR THE MIN HEAP Recursive Portion
//Parameters:
//		Array you want to copy from
//		Integer to keep track of position in array
//		Integer to keep track of position in array
template <typename T>
void MaxHeap<T>::insertRec(const T NEW_BUFFER[], int position, int secondPos) {
    //Case 1
	//If the current position is less than the maxSize, keep copying and calling on the function
	if(position < maxSize){
        buffer[position] = NEW_BUFFER[position];
        insertRec(NEW_BUFFER, position + 1, secondPos);

    }

	//Case 2
	//Used to adjust the element location and sift them until the second position is out of bounds.
    else if(secondPos >= 0 and position >= maxSize){
        siftUp(secondPos);
        siftDown(secondPos);
        insertRec(NEW_BUFFER, position, secondPos - 1);
    }

	//Case 3
	//Done with the function
    else{
        return;
    }


}

/*
 * Asymptotic Case - O(1)
 * */


//ARRAY INSERT FOR THE MAX HEAP
//Used to insert multiple elements into the array. Parameters are the
//New array you want to copy the values from, and the new size of the array
template <typename T>
void MaxHeap<T>::insertMax(const T NEW_BUFFER[], const int NEW_MAX_SIZE) {
    if(NEW_MAX_SIZE != maxSize){
        buffer = new T[NEW_MAX_SIZE];
        maxSize = NEW_MAX_SIZE;
    }
    n = NEW_MAX_SIZE;
    insertMaxRec(NEW_BUFFER, 0, ((n/2) - 1));

}


/*
 * Asymptotic Case 1 - O(1)
 *
 * Asymptotic Case 2 - O(1)
 *
 * Asymptotic Case 3 - O(1)
 * */

//Recursive portion for the MAX HEAP multiple array insert
//Parameters:
//		Array you want to copy from
//		Integer to keep track of position in array
//		Integer to keep track of position in array
template <typename T>
void MaxHeap<T>::insertMaxRec(const T NEW_BUFFER[], int position, int secondPos) {
    //Case 1
	//If the current position is less than the maxSize, keep copying and calling on the function
	if(position < maxSize){
        buffer[position] = NEW_BUFFER[position];
        insertRec(NEW_BUFFER, position + 1, secondPos);

    }

	//Case 2
	//Used to adjust the element location and sift them until the second position is out of bounds.
    else if(secondPos >= 0 and position >= maxSize){
        siftUpMax(secondPos);
        siftDownMax(secondPos);
        insertRec(NEW_BUFFER, position, secondPos - 1);
    }

	//Case 3
	//Done with the function
    else{
        return;
    }


}


/*
 * Asymptotic Case 1 - O(1)
 *
 * Asymptotic Case 2 - O(1)
 *
 * Asymptotic Case 3 - O(1)
 *
 * Asymptotic Case 4 - O(1)
 * */


//REMOVE MIN HEAP
//Removes the value at the given (parameter) position
template <typename T>
void MaxHeap<T>::remove(int r) {

	//Case 1
	//If the value is out of bounds, throw a string
	if(r >= n or n < 1 or r < 0){
		throw string("Unable to remove, parameter out of bounds");
	}
	else{
		//Case 2
		//If the position is 0, call removeRoot
		if(r == 0){
			//handle root problems in root function
			removeRoot();
		}

		//Case 3
		//If there's only two elements left in the array, just remove the element.
		else if(n - 1 == r){
			n--;
		}

		//Case 4
		//Otherwise, perform the functions below, and sift up and down
		else{
			swap(r, n - 1);
			n--;
			siftUp(r);
			siftDown(r);
		}
	}
}

/*
 * Asymptotic Case 1 - O(1)
 *
 * Asymptotic Case 2 - O(1)
 *
 * Asymptotic Case 3 - O(1)
 *
 * Asymptotic Case 4 - O(1)
 * */


//REMOVE MAX HEAP
//Functions the same way as the MIN HEAP removal, except calls on MAX HEAP versions instead
template <typename T>
void MaxHeap<T>::removeMax(int r) {
	//Case 1
	if(r >= n or n < 1 or r < 0){
		throw string("Unable to remove, parameter out of bounds");
	}
	else{
		//Case 2
		if(r == 0){
			//handle root problems in root function
			removeRootMax();
		}

		//Case 3
		else if(n - 1 == r){
			n--;
		}

		//Case 4
		else{
			swap(r, n - 1);
			n--;
			siftUpMax(r);
			siftDownMax(r);
		}
	}
}

/*
 * Asymptotic Case 1 - O(1)
 *
 * Asymptotic Case 2 - O(1)
 *
 * Asymptotic Case 3 - O(n)
 * */

//REMOVE ROOT MIN HEAP
//Remove element [0] in the array
template <typename T>
void MaxHeap<T>::removeRoot() {

	//Case 1
	//If there is no root
	if(n < 1){
		throw string("Cannot remove root, nothing available.");
	}

	//Case 2
	//If the root is the only element, just remove
	else if(n == 1){
		n--;
	}

	else{
		//Case 3
		//Otherwise, swap with the last element, delete, and sift the element down
		cout << "here" << endl;
		swap(0, n - 1);
		cout << "here" << endl;
		n--;
		cout << "here" << endl;
		siftDown(0);
	}
}


/*
 * Asymptotic Case 1 - O(1)
 *
 * Asymptotic Case 2 - O(1)
 *
 * Asymptotic Case 3 - O(n)
 * */
//REMOVE ROOT MAX HEAP
//Performs the same functions as the MIN HEAP version
template <typename T>
void MaxHeap<T>::removeRootMax() {

	//Case 1
	if(n < 1){
		throw string("Cannot remove root, nothing available.");
	}

	//Case 2
	else if(n == 1){
		n--;
	}

	//Case 3
	else{
		cout << "swapping " << buffer[0] << " and " << buffer[n - 1] << endl;
		swap(0, n - 1);
		n--;
		siftDownMax(0);
	}
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * Asymptotic Analysis Case 2 - O(1)
 *
 * Asymptotic Analysis Case 3 - O(n)
 *
 * Asymptotic Analysis Case 4 - O(1)
 *
 * Asymptotic Analysis Case 5 - O(n)
 * */


//SIFT DOWN MIN HEAP
//Sift down function to get the element to it's correct spot by moving it down.
//The parameter is the current position of the element
template <typename T>
void MaxHeap<T>::siftDown(int r) {
	cout << "in this function" << endl;
	//Case 1
	//If there are no elements below to swap with, return
    if(isLeaf(r) == true){
    	cout << "I'm a leaf!" << endl;
        return;
    }

    //Otherwise, check the values of the children elements below.
    //If there are any that are out of position, swap places with them, and call the function again
    else{
    	cout << "in here!" << endl;
        int leftPos = getLeft(r);
        int smaller = leftPos;
        int rightPos = getRight(r);

        //in the case there is no right position
        if(rightPos == -100){
        	//Case 2
            if(buffer[smaller] >= buffer[r]){
                return;
            }

            //Case 3
            else{
                swap(smaller, r);
                r = smaller;
                siftDown(r);
            }
        }

        //if there is a right position
        else{
            if(buffer[rightPos] < buffer[leftPos]){
                smaller = rightPos;
            }

            //Case 4
            if(buffer[smaller] >= buffer[r]){
            	return;
            }

            //Case 5
            else{
                swap(smaller, r);
                r = smaller;
                siftDown(r);

            }
        }
    }
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * Asymptotic Analysis Case 2 - O(1)
 *
 * Asymptotic Analysis Case 3 - O(n)
 * */


//SIFT UP MIN HEAP
//Moves the Given element up until it is in it's correct position.
//Parameter is the position of the element
template <typename T>
void MaxHeap<T>::siftUp(int r) {
	//Case 1
	//If the element is at the root, return since it does not need to compare.
    if(r <= 0){
        return;
    }
    //Otherwise, get the parent value and compare it with this element. If it's out of place,
    //Switch, and repeat the process
    else{
        int parent;
        parent = getParent(r);

        //Case 2
        if(buffer[r] >= buffer[parent]){
            return;
        }

        //Case 3
        else if(buffer[r] < buffer[parent]){
            swap(r, parent);
            r = parent;
            siftUp(r);
        }
    }
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * Asymptotic Analysis Case 2 - O(1)
 *
 * Asymptotic Analysis Case 3 - O(n)
 *
 * Asymptotic Analysis Case 4 - O(1)
 *
 * Asymptotic Analysis Case 5 - O(n)
 * */


//SIFT DOWN MAX HEAP
//Works the same way as the MIN HEAP sift down
template <typename T>
void MaxHeap<T>::siftDownMax(int r) {

	//Case 1
    if(isLeaf(r) == true){
        return;
    }
    else{
        int leftPos = getLeft(r);
        int bigger = leftPos;
        int rightPos = getRight(r);

        if(rightPos == -100){
        	//Case 2
        	if(buffer[bigger] <= buffer[r]){
        		return;
        	}

        	//Case 3
        	else{
        		swap(bigger, r);
        		r = bigger;
        		siftDownMax(r);
        	}
        }

        else{
            if(buffer[rightPos] > buffer[leftPos]){
            	bigger = rightPos;
            }

            //Case 4
            if(buffer[bigger] <= buffer[r]){
            	return;
            }

            //Case 5
            else{
        		swap(bigger, r);
        		r = bigger;
        		siftDownMax(r);
            }
        }
    }
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * Asymptotic Analysis Case 2 - O(1)
 *
 * Asymptotic Analysis Case 3 - O(n)
 * */


//SIFT UP MAX HEAP
//Works the same way as the siftUp Min Heap
template <typename T>
void MaxHeap<T>::siftUpMax(int r) {

	//Case 1
    if(r <= 0){
        return;
    }


    else{
        int parent;
        parent = getParent(r);
        //Case 2
        if(buffer[r] <= buffer[parent]){
            return;
        }

        //Case 3
        else if(buffer[r] > buffer[parent]){
            swap(r, parent);
            r = parent;
            siftUpMax(r);
        }
    }
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Constructor for the Heap, takes in an integer as an argument that acts as
//The size of the array, and set's the current array length to 0
template <typename T>
MaxHeap<T>::MaxHeap(int i)
: buffer(new T[i]), n(0), maxSize(i) { }


/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Function used to copy another object, takes in a MaxHeap as it's argument
template <typename T>
MaxHeap<T>::MaxHeap(const MaxHeap<T>& copyObj) {
    copy(copyObj);
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Operator overloading, allows the user to overwrite their current Heap with another one using "="
template <typename T>
MaxHeap<T>& MaxHeap<T>::operator=(const MaxHeap<T>& rightObj) {
    if (this != &rightObj) {
        delete[] buffer;
        copy(rightObj);
    }
    return *this;
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 * */
//Destructor, deletes the arrays
template <typename T>
MaxHeap<T>::~MaxHeap() {
    delete[] buffer;
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Actual copy function. Changes the maxSize and n values, and allocates a new size for the buffer.
//Calls on the recursive function to input/change it's own values
template <typename T>
void MaxHeap<T>::copy(const MaxHeap<T>& copyObj) {
    maxSize = copyObj.maxSize;
    n = copyObj.n;
    buffer = new T[maxSize];

    copyRec(copyObj, 0);
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Recursive function for copy. Takes in a MaxHeap and an integer for it's parameters.
template <typename T>
void MaxHeap<T>::copyRec(const MaxHeap<T>& copyObj, int position) {
    //If the inputted position is out of bounds, stop.
	if(position >= n){
        return;
    }

	//Otherwise keep copying and calling on the function with a new position
    else{
        buffer[position] = copyObj.buffer[position];
        copyRec(copyObj, position + 1);
    }
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Function used to find a specific element in the array. Calls on the recursive portion
//Parameter is the element/data value the user is trying to find.
template <typename T>
int MaxHeap<T>::find(const T& target) const {
    int i = findRec(target, 0);
    return i;
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Recursive portion of the find function.
//Parameter is the element/data value the user is trying to find,
//As well as an integer that acts as the current position in the array.
template <typename T>
int MaxHeap<T>::findRec(const T& target, int position) const {
	//If out of bounds, throw string
    if(position >= n){
        throw string("find: error, unable to locate the target");
    }
    //If the target has been found, return it's position
    else if(buffer[position] == target){
            return position;
    }
    //Otherwise, keep calling on the function with an updated position.
    findRec(target, position + 1);
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Used to help create and input the MaxHeap
template <typename T>
BinaryTree<T>* MaxHeap<T>::getLeft() const {
    throw string("getLeft: error, not allowed for a heap");
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Used to determine if the given position (parameter) has a left child.
//If it does, return that postion
template <typename T>
int MaxHeap<T>::getLeft(int r) const {
	//If there are any left child functions, return that position. Otherwise, throw a string.
	if (r < 0 || r > n / 2 - 1) {
        throw string("getLeft: error, this index has no left child");
    }

    return 2 * r + 1;
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Function to return the max size of the array
template <typename T>
int MaxHeap<T>::getMaxSize() const {
    return maxSize;
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Determines if the given parameter/position has a parent.
//If it does, return that value, but otherwise throw a string
template <typename T>
int MaxHeap<T>::getParent(int r) const {
    if (r <= 0) {
        throw string("getParent: error, this index has no parent");
    }

    return (r - 1) / 2;
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */
//Used to help create and input the MaxHeap

template <typename T>
BinaryTree<T>* MaxHeap<T>::getRight() const {
    throw string("getRight: error, not allowed for a heap");
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Used to determine if the given position (parameter) has a right child.
//If it does, return that postion
//Otherwise, return the out of bounds number
template <typename T>
int MaxHeap<T>::getRight(int r) const {
    if (r < 0 || r > ceil(n / 2.0) - 2) {
    	return -100;
    }
        return 2 * r + 2;
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */


template <typename T>
int MaxHeap<T>::getTailPos(int level) const {
    //If the level is the root level, just return the that
	if (level == 0) {
        return 0;
    }
	//Otherwise return the calculations
    else {
        return pow(2, level) + getTailPos(level - 1);
    }
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

template <typename T>
T MaxHeap<T>::getValue() const {
    throw string("getValue: error, not allowed for a heap");
}

/*
 * Asymptotic Analysis Cases - O(1)
 * */

//Returns the value at the given position if possible
template <typename T>
T MaxHeap<T>::getValue(int r) const {
    if (r < 0 || r >= n) {
        throw string("getValue: error, index position is invalid");
    }

    return buffer[r];
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Calculates the height of the tree
template <typename T>
int MaxHeap<T>::height() const {
    return ceil(log2(n + 1));
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Description in .hpp
template <typename T>
bool MaxHeap<T>::isLeaf() const {
    throw string("isLeaf: error, not allowed for a heap");
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */
//Description in .hpp
template <typename T>
bool MaxHeap<T>::isLeaf(int r) const {
    return r > n / 2 - 1 && r < n;
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 * */
//Description in .hpp
template <typename T>
bool MaxHeap<T>::isTailPos(int r, int level) const {
    return r == getTailPos(level);
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 * */
//Description in .hpp
template <typename T>
int MaxHeap<T>::numLeaves() const {
    return ceil(n / 2.0);
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Description in .hpp
template <typename T>
int MaxHeap<T>::numNodes() const {
    return n;
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Description in .hpp
template <typename T>
void MaxHeap<T>::setLeft(BinaryTree<T>* l) {
    throw string("setLeft: error, not allowed for a heap");
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Description in .hpp
template <typename T>
void MaxHeap<T>::setRight(BinaryTree<T>* r) {
    throw string("setRight: error, not allowed for a heap");
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Description in .hpp
template <typename T>
void MaxHeap<T>::setValue(const T& v) {
    throw string("setValue: error, not allowed for a heap");
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Description in .hpp
template <typename T>
void MaxHeap<T>::swap(int i, int j) {
    T t = buffer[i];
    buffer[i] = buffer[j];
    buffer[j] = t;
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 *
 *Asymptotic Analysis Case 2 - O(n)
 * */

template <typename T>
void MaxHeap<T>::display(int position){

	//if else statements to check if the array is either empty or
	//is going out of bounds. Otherwise, keep displaying and calling
	//on itself again

	//Case 1
	if(n == 0){
		cout << "EMPTY" << endl;
	}
	else if(position >= n){
		return;
	}
	else{
		//Case 2
		cout << buffer[position] << endl;
		display(position + 1);
	}
}


/*
 * Asymptotic Analysis - O(1) in all cases
 *
 *Function to use pokeballs. Takes the first element in the array
   and removes it, and then returns the value. No parameters
 * */


template <typename T>
int MaxHeap<T>::ballUse(){
	if(n == 0){
		cout << "inside the ballUse function, none left to use" << endl;
		return 0;
	}
	else{
//		cout << "inside the ballUse function" << endl;
//		cout << "buffer[0]" << buffer[0] << endl;
		int temp = buffer[0];
//		cout << "removing the root" << endl;
		remove(0);
		return temp;

	}
}


/*
 * Asymptotic Analysis - O(1) in all cases
 *
 * Function to use potions. Takes the first element in the array
   and removes it, and then returns the value. No parameters
 *
 * */

template <typename T>
int MaxHeap<T>::potionUse(){
	//An if else statement to check the length of the array. If there are none left,
	//return 0.
	if(n == 0){
		cout << "inside the potionUse function, none left to use" << endl;
		return 0;
	}
	else{
		cout << "inside the potionUse function" << endl;
		cout << "buffer[0] - " << buffer[0] << endl;
		int temp = buffer[0];
		cout << "removing the root" << endl;
		removeMax(0);
		return temp;

	}
}


