#ifndef JSON_CONVERTER_H
#define JSON_CONVERTER_H

#include <fstream>
#include <unordered_map>
#include <string>
#include <vector>
#include <json.hpp>
#include <iostream>

#define L(x) ("L" + std::to_string(x))

using std::unordered_map;
using std::string;
using std::vector;
using namespace nlohmann;

enum DsaType{
  GRAPH_TREE = 0,
  VECTOR = 1,
  MATRIX = 2
};


class JsonManager{
private:
  //!!! AbstractNodes will not be removed during running so you can check if exists simply by global_id > id?


public:
  static json data;
  static unsigned int total_listeners;
  JsonManager() = delete;

  /*
    {
      "specifiers" : 
      {
        "total_listeners" : total_listeners,
        "types" : unknown,
      },

      "nodes" : [ tüm listenerların nodeları bir arada
      {"id" : 0, "label" : "sıfır"},
      {"id" : 1, "label" : "bir"},
      ] ,

      "bases" : 
      {
        "L0" : 
        {
          "root" : node_id,
          "0" : [{"id" : 3, "weight" : ""},{"id" : 8, "weight" : ""}],
          "1" : [{"id" : 2, "weight" : ""},{"id" : 8, "weight" : "l"}],
        }
        "L1" : 
        {
          "root" : node_id,
          "100" : [{"id" : 8, "weight" : ""}],
          "1" : [{"id" : 2, "weight" : ""},{"id" : 8, "weight" : "l"}],
        }
      }
      "diffs" :
      {
        "L0" : 
        [
          {
            "added_nodes" : [{"id" : 192, "label" : "name"}],
            "removed_nodes" : [{"id" : 192, "label" : "name"}]
            "added_edges" : [{"from" : 2, "to" : 5 , "weight" : "5"}]
            "removed_edges" : [{"from" : 2, "to" : 5 }]
            "weights_changed" : [{"from" : 2, "to" : 5 , "weight" : "8===9"}]
            "nodes_changed" : [{"id" : 5 , "weight" : "89===87"}] // === is delimeter
            "root_id" : 5
          },
          {
            "added_nodes" : [{"id" : 192}],//you don't need the labels
            "removed_nodes" : [{"id" : 191}]
            "added_edges" : [{"from" : 2, "to" : 5 , "weight" : "5"}]
            "removed_edges" : [{"from" : 2, "to" : 5 }]
            "weights_changed" : [{"from" : 2, "to" : 5 , "weight" : "8"}]
            "nodes_changed" : [{"id" : 5 , "weight" : "89"}]
          },
        ]
      }

    }
   */

  static void add_node_graph_json(unsigned int node_id, string label){
    data["nodes"].push_back({});
    data["nodes"][node_id]["label"] = label;
    data["nodes"][node_id]["id"] = node_id;
  }

  static void update_node_graph_json(unsigned int node_id, string label){
    auto &string_label = data["nodes"][node_id]["label"];
    if( string_label == ""){
      string_label = label;
    }
    else{
      return;
    }
  }


  //json base keys ["specifiers", "nodes", "bases", "diffs"]
  static unsigned int listener_update(DsaType type){
    if(data.contains("specifiers") == false){
      data["specifiers"]["total_listeners"] = 1;
      data["specifiers"]["types"] = json::array();
      data["bases"]["L0"];
      data["diffs"]["L0"] = json::array();

      data["specifiers"]["types"].push_back(type);
      return total_listeners++;
    }
    else{
      data["specifiers"]["total_listeners"] = total_listeners + 1;
      data["specifiers"]["types"].push_back(type);
      data["bases"][L(total_listeners)];
      data["diffs"][L(total_listeners)] = json::array();
      return total_listeners;
    }
  }

  static void save_json_atexit(){
    std::ofstream dsa_file("ds.txt");
    if(!dsa_file.is_open()){
      std::cerr<<"Could not create the file!"<<std::endl;
    }
    std::cout<<"Saving data before exit"<<std::endl;
    dsa_file << JsonManager::data.dump(4);
    dsa_file.close();
  }

  static void save_json_signal(int signal_id){
    std::ofstream dsa_file("ds.txt");
    if(!dsa_file.is_open()){
      std::cerr<<"Could not create the file!"<<std::endl;
    }
    std::cout<<"Saving data before crash"<<std::endl;
    dsa_file << JsonManager::data.dump(4);
    dsa_file.close();
    std::exit(signal_id);
  }
};




#endif
