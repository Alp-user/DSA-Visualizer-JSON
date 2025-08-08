#include <iostream>
#include "interface.hpp"
//#include "json.hpp"

#include <string>
#include <vector>
#include <unordered_map>
//#include <json_converter.hpp>

using std::string;
using std::vector;
using std::unordered_map;
using namespace nlohmann;

template <typename T>
struct NodeA : public AbstractNode {

  NodeA(const T& data, NodeA *left = nullptr, NodeA *right = nullptr): 
    data(data), left(left), right(right) {}
  T data;
  NodeA *left, *right;

  virtual vector<const AbstractNode*> nexts() const override {
    vector<const AbstractNode*> next_list;
    if(left != nullptr){
      next_list.push_back(left);
    }
    if(right != nullptr){
      next_list.push_back(right);
    }
    return next_list;
  }

  virtual string weightify(const AbstractNode* other) const override{
    return std::to_string(data) + other->stringify();
  }

  virtual string stringify() const override{
    return ("Node data: " + std::to_string(data));
  }
};



// template <>
// vector<const NodeA*> nexts(const NodeA* NodeA_ptr) {
//     vector<const NodeA*> next_ptrs;
//     for (const auto& neighbor : NodeA_ptr->neighbors) {
//         next_ptrs.push_back(neighbor);
//     }
//     return next_ptrs;
// }

int main(){
  NodeA<int>* root_ptr = new NodeA<int>(4, 
      new NodeA<int>(3, new NodeA<int>(5), new NodeA<int>(6, nullptr, nullptr)),
      nullptr);

  root_ptr->left->right->right = root_ptr;

  AbstractNode* current = root_ptr;
  Listener first_listener;
  first_listener.graph_listen(current, "first_call");
  first_listener.graph_listen(current, "second_call");
  delete root_ptr->left->right;
  root_ptr->left->right = nullptr;
  first_listener.graph_listen(current,"third_call");
  std::cout<<"Label changes below"<<std::endl;
  root_ptr->data = 18;
  root_ptr->left->data = 900;
  root_ptr->left->right = new NodeA<int>(8, nullptr, new NodeA<int>(892, nullptr, root_ptr));
  first_listener.graph_listen(current, "fourth_call");

  Listener second_listener;
  second_listener.graph_listen(root_ptr->left,"fifth_call");
  second_listener.graph_listen(root_ptr->left->right, "sixth_call");

  std::string pretty_json = JsonManager::data.dump(4);
  std::cout << "\nPretty JSON:\n" << pretty_json << std::endl;
  



  // NodeAA->neighbors.push_back(NodeAB);
  // NodeAA->neighbors.push_back(NodeAC);
  // NodeAB->neighbors.push_back(NodeAD);
  // NodeAC->neighbors.push_back(NodeAD);
  // NodeAC->neighbors.push_back(NodeAA);
  // NodeAC->neighbors.push_back(NodeAB);

  // Listener<NodeA> listener;
  // listener.user_to_graph(NodeAA);


  return 0;
}
