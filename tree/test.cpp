// ../cpp/tree/test.cpp
#include "../utilities.hpp"
#include "../Nodes.hpp"

template <typename T>
class Solution
{
public:
  bool isBST(TreeNode<T> *root)
  {
    if (!root || isLeaf(root))
      return true;
    int minData = -1;
    return inorder(root, minData);
  }

private:
  bool inorder(TreeNode<T> *node, int &minData)
  {
    if (!node)
      return true;
    if (isLeaf(node))
    {
      if (minData == -1)
        minData = node->data;
      return true;
    }
    else if (node->data < minData)
    {
      cout << "FALSE: " << node->data << ", " << minData << endl;
      return false;
    }

    bool res = inorder(node->left, minData);
    cout << node->data << ", " << minData << endl;
    minData = node->data;
    return res && inorder(node->right, minData);
  }

  bool isLeaf(TreeNode<T> *n)
  {
    return !n->left && !n->right;
  }
};

int main()
{
  vs vs0{"10", "5", "20", "N", "N", "9", "25"};
  auto root = build_tree_from_strings(vs0);

  BST<int> bst(root);
  //bst.build_tree(vi{4, 2, 7, 1, 3, 6, 9});
  bst.printInOrderTraversal();

  Solution<int> sol;
  cout <<'\n' << sol.isBST(root);

  return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started:
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
