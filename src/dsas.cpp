#include <dsas.hpp>
#include <iostream>
#include <json_converter.hpp>

void graph::add_edge(unsigned int from_id, unsigned int to_id, string&& weight){
  edge_list.emplace_back(Edge(from_id, to_id, std::move(weight))); 
  adj_list[from_id].push_back(edge_list.size() - 1);
  adj_list_lookup[from_id][to_id] = edge_list.size() - 1;
}

void graph::add_node(unsigned int node_id, string&& label){
  auto check = node_list.find(node_id);
  assert(check == node_list.end());
  node_list.emplace(node_id, EnumNode(Node(node_id, std::move(label))));
}


//compares the calling against the parameter
void graph::compare_graph_nodes( graph& other,vector<unsigned int>& added_nodes, vector<unsigned int>& removed_nodes, vector<pair<unsigned int, unsigned int>>& changed_nodes){
  for(auto& current : this->node_list){
    auto other_current = other.node_list.find(current.first); //this is a pointer!!!
    if(other_current == other.node_list.end()){
      added_nodes.push_back(current.first);
      JsonManager::update_node_graph_json(current.first,current.second.node.label);//added nodes may not have labels
    }
    else{
      if(current.second.node.label != other_current->second.node.label){
        changed_nodes.push_back(pair(current.first, other_current->first));//keys in node_list
      }
      other_current->second.removed = true;
    }
  }
  for(const auto& current : other.node_list){
    if(current.second.removed == true){
      continue;
    }
    removed_nodes.push_back(current.first);//Matches were already removed so ones that are left are removed
  }
}

void graph::compare_graph_edges(graph& other,vector<unsigned int>& added_edges, vector<unsigned int>& removed_edges, vector<pair<unsigned int, unsigned int>>& changed_edges){
  //traversing adj_list to find what nodes were completely added and add all neighbors
  for(const auto& [from_id, edge_list_indices_vec] : this->adj_list){
    auto other_current = other.adj_list.find(from_id);
    if(other_current == other.adj_list.end()){
      for(const auto& index : edge_list_indices_vec){//it is a pair: first id, second weight
        added_edges.push_back(index);
      }
    }
    else{
      //traversing neighbors of current node and comparing with other to find added
      auto lookup_map = other.adj_list_lookup[from_id];
      for(const auto& index : edge_list_indices_vec){
        const auto& other_edge_itr = lookup_map.find(edge_list[index].to_id);
        if(other_edge_itr == lookup_map.end()){
          added_edges.push_back(index);
        }
        else {
          const auto& other_index = other_edge_itr->second;
          if(edge_list[index].weight != other.edge_list[other_index].weight){
            changed_edges.push_back(pair(index, other_index));
          }
        }
      }

      //traversing neighbors of old node's neighbors to find what was removed
      lookup_map = adj_list_lookup[from_id];
      for(const auto& other_index : other_current->second){
        if(lookup_map.find(other.edge_list[other_index].to_id) == lookup_map.end()){
          removed_edges.push_back(other_index);
        }
      }
    }
  }

  //traversing old adj_list to find what nodes were completely removed and remove all neighbors
  for(const auto& current : other.adj_list){
    auto other_current = this->adj_list.find(current.first);
    if(other_current == this->adj_list.end()){
      for(const auto& other_index : current.second){//it is a pair: first id, second weight
        removed_edges.push_back(other_index);
      }
    }
  }
}

void graph::debug_print() const {
  std::cout << "--- Graph State ---" << std::endl;
  std::cout << "Nodes:" << std::endl;
  for (const auto& [id, enum_node] : node_list) {
    std::cout << "  - id: " << enum_node.node.id << ", label: '" << enum_node.node.label << "', removed: " << enum_node.removed << std::endl;
  }
  std::cout << "Edges:" << std::endl;
  for (const auto& edge : edge_list) {
    std::cout << "  - from: " << edge.from_id << ", to: " << edge.to_id << ", weight: '" << edge.weight << "'" << std::endl;
  }
  std::cout << "Adjacency List:" << std::endl;
  for (const auto& [from_id, edges] : adj_list) {
    std::cout << "  - from: " << from_id << std::endl;
    for (const auto& edge_index : edges) {
      const auto& edge = edge_list[edge_index];
      std::cout << "    -> to: " << edge.to_id << ", weight: '" << edge.weight << "'" << std::endl;
    }
  }
  std::cout << "Adjacency List Lookup:" << std::endl;
  for (const auto& [from_id, lookup_map] : adj_list_lookup) {
    std::cout << "  - from: " << from_id << std::endl;
    for (const auto& [to_id, edge_index] : lookup_map) {
      const auto& edge = edge_list[edge_index];
      std::cout << "    -> to: " << to_id << ", weight: '" << edge.weight << "'" << std::endl;
    }
  }
  std::cout << "-----------------" << std::endl;
}


unordered_map<unsigned int,graph> graph::graph_dsas = {};



