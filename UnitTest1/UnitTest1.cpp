#include "pch.h"
#include "CppUnitTest.h"
#include "../3.10/Source.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;


namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestHeightSimpleTree)
		{
			//      1
			//     / \
			//    2   3
			Node* root = new Node(1);
			root->left = new Node(2);
			root->right = new Node(3);

			int result = getHeight(root);

			Assert::AreEqual(2, result);
		}
	};
}