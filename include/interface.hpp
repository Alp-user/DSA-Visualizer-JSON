#ifndef INTERFACE_H
#define INTERFACE_H

#include <cstdlib>
#include <iostream>
#include <vector>
#include <string>
#include <json_converter.hpp>
#include <concepts>
#include <json.hpp>
#include <dsas.hpp>
#include <unordered_set>
#include <queue>
#include <thread>
#include <csignal>

#define L(x) ("L" + std::to_string(x))
#define DELIMETER ===

using std::queue;
using std::vector;
using std::string;
using std::unordered_set;
using namespace nlohmann;
using std::thread;


class AbstractNode{
public:
  unsigned int node_id;
  static unsigned int global_id;
  AbstractNode(): node_id(global_id++){
    JsonManager::add_node_graph_json(node_id, "");
  }

  virtual string stringify() const{
    return std::to_string(node_id);
  }

  virtual string weightify(const AbstractNode* other_end) const{
    return "";
  }

  virtual vector<const AbstractNode*> nexts() const = 0 ;

  virtual ~AbstractNode() = default;
};

class Listener{
private:
  unsigned int listener_id;

public:
  Listener(): listener_id(JsonManager::listener_update(GRAPH_TREE)){
    graph::graph_dsas[listener_id] = graph();
    if(listener_id == 0){
      std::atexit(JsonManager::save_json_atexit);
      std::signal(SIGINT, JsonManager::save_json_signal);
      std::signal(SIGTERM, JsonManager::save_json_signal);
      std::signal(SIGSEGV, JsonManager::save_json_signal);
      std::signal(SIGFPE, JsonManager::save_json_signal);
    }
  }

  void graph_listen(const AbstractNode *node_ptr, const char* note = ""){
    //JsonManager::listener_update(GRAPH_TREE);
    if(JsonManager::data["bases"][L(listener_id)].empty() == true){
      user_to_graph(node_ptr, note);
    }
    else{
      user_graph_comparision(node_ptr, note);
    }
  }

  void user_to_graph(const AbstractNode* node_ptr, const char* note = ""){
    queue<const AbstractNode*> bfs_queue;
    unordered_set<unsigned int>  visited;

    auto &current_graph = graph::graph_dsas[listener_id];
    auto &current_json_map = JsonManager::data["bases"][L(listener_id)];

    bfs_queue.push(node_ptr);
    visited.insert(node_ptr->node_id);
    current_json_map["root"] = node_ptr->node_id;
    current_json_map["note"] = note;


    const AbstractNode* active_ptr;
    while(!bfs_queue.empty()){
      active_ptr = bfs_queue.front(); bfs_queue.pop();
      std::cout << "  Processing node " << active_ptr->node_id << " in user_to_graph" << std::endl;
      current_graph.add_node(active_ptr->node_id, active_ptr->stringify());

      JsonManager::update_node_graph_json(active_ptr->node_id,active_ptr->stringify());
      auto &current_adjacency_array = current_json_map[std::to_string(active_ptr->node_id)] = json::array();

      vector<const AbstractNode*>neighbors = active_ptr->nexts();
      for(const auto& ptr : neighbors){
        if(visited.find(ptr->node_id) == visited.end()){
          bfs_queue.push(ptr);
          visited.insert(ptr->node_id);
        }
        string weight = active_ptr->weightify(ptr);
        current_adjacency_array.push_back({{std::to_string(ptr->node_id),weight}});
        current_graph.add_edge(active_ptr->node_id, ptr->node_id, std::move(weight));
      }
    }
    current_graph.debug_print();
  } 

  void user_graph_comparision(const AbstractNode* node_ptr, const char* note = ""){
    queue<const AbstractNode*> bfs_queue;
    unordered_set<unsigned int>  visited;
    graph new_graph;

    bfs_queue.push(node_ptr);
    visited.insert(node_ptr->node_id);
    new_graph.add_node(node_ptr->node_id, node_ptr->stringify());

    const AbstractNode* active_ptr;
    int loop_count = 0;
    while(!bfs_queue.empty()){
      active_ptr = bfs_queue.front(); bfs_queue.pop();

      vector<const AbstractNode*>neighbors = active_ptr->nexts();
      for(const auto& ptr : neighbors){
        if(visited.find(ptr->node_id) == visited.end()){
          bfs_queue.push(ptr);
          visited.insert(ptr->node_id);
          new_graph.add_node(ptr->node_id, ptr->stringify());
        }
        new_graph.add_edge(active_ptr->node_id, ptr->node_id, active_ptr->weightify(ptr) );
      }
    }
    new_graph.debug_print();
    compare_graphs(new_graph, node_ptr, note);
  } 

  void compare_graphs(graph& new_graph, const AbstractNode* node_ptr, const char* note = ""){
    std::cout << "--- Comparing Graphs ---" << std::endl;
    std::cout << "New graph:" << std::endl;
    auto &current_graph = graph::graph_dsas[listener_id];
    
    auto &main_array = JsonManager::data["diffs"][L(listener_id)];
    main_array.push_back({});
    auto &current_object = main_array[main_array.size() - 1];

    auto &added_nodes = current_object["added_nodes"];
    auto &removed_nodes = current_object["removed_nodes"];
    auto &added_edges = current_object["added_edges"];
    auto &removed_edges = current_object["removed_edges"];
    auto &weights_changed = current_object["weights_changed"];
    auto &labels_changed = current_object["labels_changed"];

    added_nodes =
      removed_nodes =
        added_edges =
          removed_edges =
            weights_changed =
              labels_changed = json::array();

    vector<unsigned int> added_nodes_vec;
    vector<unsigned int> removed_nodes_vec;
    vector<unsigned int> added_edges_vec;
    vector<unsigned int> removed_edges_vec;
    vector<pair<unsigned int, unsigned int>> labels_changed_vec;
    vector<pair<unsigned int, unsigned int>> weights_changed_vec;

    thread t1(
    &graph::compare_graph_nodes,&new_graph, std::ref(current_graph) , std::ref(added_nodes_vec), std::ref(removed_nodes_vec), std::ref(labels_changed_vec));
      
    thread t2(
    &graph::compare_graph_edges,&new_graph, std::ref(current_graph) , std::ref(added_edges_vec), std::ref(removed_edges_vec), std::ref(weights_changed_vec));

    t1.join();
    t2.join();
    std::cout << "\n--- Populating JSON diff ---" << std::endl;
    current_object["root_id"] = node_ptr->node_id;
    current_object["note"] = note;

    std::cout << "Added nodes: " << added_nodes_vec.size() << std::endl;
    for(size_t i = 0; i<added_nodes_vec.size(); i++){
      auto node_id = added_nodes_vec[i];
      auto& node_info = new_graph.node_list.at(node_id);
      std::cout << "  - Added node: id=" << node_id << ", label='" << node_info.node.label << "'" << std::endl;
      added_nodes.push_back({{"id", added_nodes_vec[i]}});
    }

    std::cout << "Removed nodes: " << removed_nodes_vec.size() << std::endl;
    for(size_t i = 0; i<removed_nodes_vec.size(); i++){
      auto node_id = removed_nodes_vec[i];
      auto& node_info = current_graph.node_list.at(node_id);
      std::cout << "  - Removed node: id=" << node_id << ", label='" << node_info.node.label << "'" << std::endl;
      removed_nodes.push_back({{"id", removed_nodes_vec[i]}});
    }

    std::cout << "Added edges: " << added_edges_vec.size() << std::endl;
    for(size_t i = 0; i<added_edges_vec.size(); i++){
      auto& edge = new_graph.edge_list.at(added_edges_vec[i]);
      std::cout << "  - Added edge: from=" << edge.from_id << ", to=" << edge.to_id << ", weight='" << edge.weight << "'" << std::endl;
      added_edges.push_back({{"from_id", new_graph.edge_list.at(added_edges_vec[i]).from_id},
          {"to_id", new_graph.edge_list.at(added_edges_vec[i]).to_id},
          {"weight", new_graph.edge_list.at(added_edges_vec[i]).weight}});
    }

    std::cout << "Removed edges: " << removed_edges_vec.size() << std::endl;
    for(size_t i = 0; i<removed_edges_vec.size(); i++){
      auto& edge = current_graph.edge_list.at(removed_edges_vec[i]);
      std::cout << "  - Removed edge: from=" << edge.from_id << ", to=" << edge.to_id << ", weight='" << edge.weight << "'" << std::endl;
      removed_edges.push_back({{"from_id", current_graph.edge_list.at(removed_edges_vec[i]).from_id},
          {"to_id", current_graph.edge_list.at(removed_edges_vec[i]).to_id},
          {"weight", current_graph.edge_list.at(removed_edges_vec[i]).weight}});
    }

    std::cout << "Label changes: " << labels_changed_vec.size() << std::endl;
    for(size_t i = 0; i<labels_changed_vec.size(); i++){
      auto node_id = labels_changed_vec[i].first;
      auto& old_label = current_graph.node_list.at(node_id).node.label;
      auto& new_label = new_graph.node_list.at(node_id).node.label;
      std::cout << "  - Label change: node_id=" << node_id << ", old='" << old_label << "', new='" << new_label << "'" << std::endl;
      labels_changed.push_back({{"id", labels_changed_vec[i].first},
          {"label", current_graph.node_list.at(labels_changed_vec[i].first).node.label
          +"==="+
          new_graph.node_list.at(labels_changed_vec[i].first).node.label}});
    }

    std::cout << "Weight changes: " << weights_changed_vec.size() << std::endl;
    for(size_t i = 0; i<weights_changed_vec.size(); i++){
      auto& old_edge = current_graph.edge_list.at(weights_changed_vec[i].first);
      auto& new_edge = new_graph.edge_list.at(weights_changed_vec[i].second);
      std::cout << "  - Weight change: edge from=" << new_edge.from_id << " to=" << new_edge.to_id << ", old='" << old_edge.weight << "', new='" << new_edge.weight << "'" << std::endl;
      weights_changed.push_back({{"from_id", new_graph.edge_list.at(weights_changed_vec[i].second).from_id},
          {"to_id", new_graph.edge_list.at(weights_changed_vec[i].second).to_id},
          {"label",current_graph.edge_list.at(weights_changed_vec[i].first).weight
          +"==="+
          new_graph.edge_list.at(weights_changed_vec[i].second).weight}});
    }

    graph::graph_dsas[listener_id] = new_graph;//change this so that not copied every single time!!!
    std::cout << "--- Finished comparing graphs ---" << std::endl;
  }
};

    
#endif
