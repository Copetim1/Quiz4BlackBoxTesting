// Note - the autograder expects this exact include for your catch code! If you use the manual catch compilation method, be sure you put this include back before submitting.
#include <catch2/catch_test_macros.hpp>

//#include "GatorBST.h"
#include "../src/GatorBST.h"
#include <iostream>
#include <string>
#include <vector>


using namespace std;


// the syntax for defining a test is below. It is important for the name to be unique, but you can group multiple tests with [tags]. A test can have [multiple][tags] using that syntax.
TEST_CASE("Example Test Name - Change me!", "[flag]"){
	// instantiate any class members that you need to test here
	int one = 1;

	// anything that evaluates to false in a REQUIRE block will result in a failing test 
	REQUIRE(one == 1); // fix me!

	// all REQUIRE blocks must evaluate to true for the whole test to pass
	REQUIRE(true); // also fix me!
}

TEST_CASE("Test 2", "[flag]"){
	// you can also use "sections" to share setup code between tests, for example:
	int one = 1;

	SECTION("num is 2") {
		int num = one + 1;
		REQUIRE(num == 2);
	};

	SECTION("num is 3") {
		int num = one + 2;
		REQUIRE(num == 3);
	};

	// each section runs the setup code independently to ensure that they don't affect each other
}

TEST_CASE("Test Insert," "[Tim]"){
	int id = 12345678;
		std::string name = "Timmy Jr";
	SECTION("Valid UFID"){
		id = 1234567890;
		REQUIRE(GatorBST::Insert(id,name) == false);
	};

	SECTION("Valid name"){
		name = "";
		REQUIRE(GatorBST::Insert(id,name) == false);
	};

	// SECTION("Duplicate name"){
	// 	GatorBST::Insert(id,name);

	// 	REQUIRE(GatorBST::Insert(id,name) == false);
	// };

	SECTION("Duplicate ID"){
		name = "Johnny Sins";
		id = 67676767;
		GatorBST::Insert(id,name);
		
		REQUIRE(GatorBST::Insert(id,name) == false);
	};

}

TEST_CASE("Test Height", "[Tim]"){
	GatorBST tree;

	SECTION("Empty Tree") {
		REQUIRE(tree.Height() == 0);
	};

	SECTION("Full Tree") {
		int id = 12345678; std::string name = "Bob"; tree.Insert(id,name);
		id = 23456789; name = "Tim"; tree.Insert(id,name);
		id = 14456789; name = "Jason"; tree.Insert(id,name);
		id = 25456789; name = "Bang"; tree.Insert(id,name);
		id = 16456789; name = "Bomboclat";tree.Insert(id,name);
		id = 27456789;name = "Samuel";tree.Insert(id,name);
		id = 28456789;name = "Billy";tree.Insert(id,name);
		id = 29456789;name = "Jimmy";tree.Insert(id,name);
		id = 13456789;name = "Boop";tree.Insert(id,name);

		REQUIRE(tree.Height() == 6);
	};	
}

TEST_CASE("Test SearchName", "[Tim]"){
	GatorBST tree;
	int id = 12345678; std::string name = "Bob"; tree.Insert(id,name);
		id = 23456789; name = "Tim"; tree.Insert(id,name);
		id = 14456789; name = "Jason"; tree.Insert(id,name);
		id = 25456789; name = "Bang"; tree.Insert(id,name);
		id = 16456789; name = "Bomboclat";tree.Insert(id,name);
		id = 27456789;name = "Samuel";tree.Insert(id,name);
		id = 28456789;name = "Billy";tree.Insert(id,name);
		id = 29456789;name = "Jimmy";tree.Insert(id,name);
		id = 13456789;name = "Boop";tree.Insert(id,name);
		id = 22222222; name = "Bang"; tree.Insert(id,name);

	SECTION("Single name") {
		REQUIRE(tree.SearchName("Bang") == std::vector<int>{25456789});
	};

	SECTION("Duplicate names") {
		id = 22222222; name = "Bang"; tree.Insert(id,name);
		id = 11111111; name = "Bang"; tree.Insert(id,name);
		REQUIRE(tree.SearchName("Bang") == std::vector<int>{25456789, 22222222,11111111});
	};

	SECTION("No name") {
		REQUIRE(tree.SearchName("Jimmy") == std::vector<int>{});
	};
	
}

TEST_CASE("Traverse", "[Tim]"){
	GatorBST tree;
	
	SECTION("Empty Tree"){
		
		REQUIRE(tree.TraversePreorder() == std::vector<Node*>{});
		REQUIRE(tree.TraverseInorder() == std::vector<Node*>{});
		REQUIRE(tree.TraversePostorder() == std::vector<Node*>{});
	};

	int id = 12345678; std::string name = "Bob"; tree.Insert(id,name);
		id = 23456789; name = "Tim"; tree.Insert(id,name);
		id = 14456789; name = "Jason"; tree.Insert(id,name);
		id = 25456789; name = "Bang"; tree.Insert(id,name);
		id = 16456789; name = "Bomboclat";tree.Insert(id,name);
		id = 27456789;name = "Samuel";tree.Insert(id,name);
		id = 28456789;name = "Billy";tree.Insert(id,name);
		id = 29456789;name = "Jimmy";tree.Insert(id,name);
		id = 13456789;name = "Boop";tree.Insert(id,name);
		id = 22222222; name = "Bang"; tree.Insert(id,name);

	SECTION("Preorder") {
		std::vector<Node*> addresses = tree.TraversePreorder();
		std::vector<int> tempID;

		for(int i = 0; i < addresses.size(); i++){
			int temp = addresses.at(i)->ufid;
			tempID.push_back(temp);
		}
		REQUIRE(tempID == std::vector<int>{12345678, 23456789, 14456789, 13456789, 16456789, 22222222, 
			25456789, 27456789, 28456789, 29456789});

	};

	SECTION("Inorder") {
		std::vector<Node*> addresses = tree.TraverseInorder();
		std::vector<int> tempID;

		for(int i = 0; i < addresses.size(); i++){
			int temp = addresses.at(i)->ufid;
			tempID.push_back(temp);
		}

		REQUIRE(tempID == std::vector<int>{12345678, 13456789, 14456789, 16456789, 
			22222222, 23456789, 25456789, 27456789, 28456789, 29456789});
	};

	SECTION("Postorder"){
		std::vector<Node*> addresses = tree.TraversePostorder();
		std::vector<int> tempID;

		for(int i = 0; i < addresses.size(); i++){
			int temp = addresses.at(i)->ufid;
			tempID.push_back(temp);
		}

		REQUIRE(tempID == std::vector<int>{13456789, 22222222, 16456789, 14456789, 
			29456789, 28456789, 27456789, 25456789, 23456789, 12345678});
	};

}

TEST_CASE("Test Remove", "[Tim]"){
	GatorBST tree;

	int id = 12345678; std::string name = "Bob"; tree.Insert(id,name);
		id = 23456789; name = "Tim"; tree.Insert(id,name);
		id = 14456789; name = "Jason"; tree.Insert(id,name);
		id = 25456789; name = "Bang"; tree.Insert(id,name);
		id = 16456789; name = "Bomboclat";tree.Insert(id,name);
		id = 27456789;name = "Samuel";tree.Insert(id,name);
		id = 28456789;name = "Billy";tree.Insert(id,name);
		id = 29456789;name = "Jimmy";tree.Insert(id,name);
		id = 13456789;name = "Boop";tree.Insert(id,name);
		id = 22222222; name = "Bang"; tree.Insert(id,name);

	SECTION("Removes node"){
		REQUIRE(tree.Remove(29456789) == true);
	};

	SECTION("Node not present"){
		REQUIRE(tree.Remove(55555555) == false);
	}

	SECTION("Inorder successor after removal") {
		tree.Remove(23456789);
		std::vector<Node*> addresses = tree.TraversePreorder();
		std::vector<int> tempID;

		for(int i = 0; i < addresses.size(); i++){
			int temp = addresses.at(i)->ufid;
			tempID.push_back(temp);
		}

		REQUIRE(tempID == std::vector<int>{12345678, 25456789, 14456789, 13456789, 16456789, 22222222, 
			 27456789, 28456789, 29456789});
	
	};
}

// You are free to write as many tests as you want. Your credit for this
// assignment will be based on the proportion of passing tests as well as the
// number of mutants caught, so it might be a good idea to write many small,
// focused tests over a few large, potentially buggy tests...
