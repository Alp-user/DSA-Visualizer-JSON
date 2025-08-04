#ifndef DSAS_H
#define DSAS_H

#include <unordered_map>
#include <string>
#include <vector>
#include <cassert>
#include <json_converter.hpp>
#include <variant>
#include <unordered_set>

using std::unordered_map;
using std::pair;
using std::string;
using std::vector;
using std::variant;
using std::monostate;
using std::get;
using std::unordered_set;


struct Node;
struct Edge;
struct DiffGraph;
struct EnumNode;
struct EnumEdge;



//Instead of creating strings every single time it would be better to move them!!!!!
class graph{
public:
  unordered_map<unsigned int, EnumNode> node_list;
  vector<Edge> edge_list;//edges will never be moved so indices are like ids
  unordered_map<unsigned int, vector<unsigned int>> adj_list;//vector keeps indices to edge_list
  //from id to (to_id to vector index)
  unordered_map<unsigned int, unordered_map<unsigned int, unsigned int>> adj_list_lookup;
  static unordered_map<unsigned int,graph> graph_dsas;
  void add_edge(unsigned int from_id,unsigned int to_id, string&& key);
  void add_node(unsigned int node_id, string&& node_label);
  void print_graph();
  void compare_graph_nodes( graph& other,vector<unsigned int>& added_nodes, vector<unsigned int>& removed_nodes, vector<pair<unsigned int, unsigned int>>& changed_nodes);
  void compare_graph_edges(graph& other,vector<unsigned int>& added_edges, vector<unsigned int>& removed_edges, vector<pair<unsigned int, unsigned int>>& changed_edges);
  void debug_print() const;
};

struct Node{
  Node(unsigned int id, string&& label): id(id), label(label) {}
  unsigned int id;
  string label;
};

struct EnumNode{
  EnumNode(Node node, bool removed = false): node(node), removed(removed){}
  Node node;
  bool removed;
};

struct Edge{
  Edge(unsigned int from_id, unsigned int to_id, string&& weight): from_id(from_id), to_id(to_id), weight(weight) {}
  unsigned int from_id, to_id;
  string weight;
};

struct EnumEdge{
  EnumEdge(Edge edge, bool removed = false): edge(edge), removed(removed){}
  Edge edge;
  bool removed;
};

struct DiffGraph{
  vector<unsigned int> removed_nodes;
  vector<unsigned int> added_nodes;
  vector<Edge> added_edges;
  vector<Edge> removed_edges;
  vector<pair<Edge,Edge>> weights_changed;
  vector<pair <Node,Node>> labels_changes;
  unsigned int root_id;
};

struct DiffLinear{

};



#endif
