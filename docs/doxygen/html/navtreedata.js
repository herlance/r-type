/*
 @licstart  The following is the entire license notice for the JavaScript code in this file.

 The MIT License (MIT)

 Copyright (C) 1997-2020 by Dimitri van Heesch

 Permission is hereby granted, free of charge, to any person obtaining a copy of this software
 and associated documentation files (the "Software"), to deal in the Software without restriction,
 including without limitation the rights to use, copy, modify, merge, publish, distribute,
 sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:

 The above copyright notice and this permission notice shall be included in all copies or
 substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING
 BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
 DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

 @licend  The above is the entire license notice for the JavaScript code in this file
*/
var NAVTREE =
[
  [ "R-Type Project", "index.html", [
    [ "Documentation projet — Index", "index.html", null ],
    [ "API Reference Guide", "dc/ddf/md_engine_2docs_2api-reference.html", [
      [ "Table of Contents", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md13", null ],
      [ "Core Architecture", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md15", [
        [ "Entity-Component-System Overview", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md16", null ],
        [ "Core Types", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md17", null ]
      ] ],
      [ "Registry API", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md19", [
        [ "Class Definition", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md20", null ],
        [ "Entity Management", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md21", [
          [ "Spawning Entities", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md22", null ],
          [ "Destroying Entities", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md23", null ],
          [ "Entity Validation", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md24", null ]
        ] ],
        [ "Component Management", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md25", [
          [ "Component Registration", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md26", null ],
          [ "Adding Components", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md27", null ],
          [ "Removing Components", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md28", null ],
          [ "Retrieving Components", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md29", null ],
          [ "Component Queries", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md30", null ]
        ] ],
        [ "Utility Methods", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md31", [
          [ "Registry Statistics", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md32", null ]
        ] ]
      ] ],
      [ "Component API", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md34", [
        [ "Base Component Class", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md35", null ],
        [ "Component Design Patterns", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md36", [
          [ "Data-Only Components", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md37", null ],
          [ "Validation in Components", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md38", null ],
          [ "Component Serialization", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md39", null ]
        ] ]
      ] ],
      [ "System API", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md41", [
        [ "Base System Class", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md42", null ],
        [ "System Implementation Patterns", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md43", [
          [ "Single Component Systems", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md44", null ],
          [ "Multi-Component Systems", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md45", null ],
          [ "Conditional Processing Systems", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md46", null ]
        ] ],
        [ "System Performance Optimization", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md47", [
          [ "Cache Components", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md48", null ],
          [ "Spatial Partitioning for Collision Systems", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md49", null ]
        ] ]
      ] ],
      [ "Built-in Components", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md51", [
        [ "PositionComponent", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md52", null ],
        [ "VelocityComponent", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md53", null ]
      ] ],
      [ "Built-in Systems", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md55", [
        [ "MovementSystem", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md56", null ],
        [ "InputSystem", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md57", null ],
        [ "CollisionSystem", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md58", null ]
      ] ],
      [ "Error Handling", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md60", [
        [ "Exception Types", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md61", null ],
        [ "Error Handling Patterns", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md62", [
          [ "Component Access", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md63", null ],
          [ "Registry Operations", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md64", null ],
          [ "System Error Recovery", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md65", null ]
        ] ]
      ] ],
      [ "Performance Guidelines", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md67", [
        [ "Memory Management", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md68", [
          [ "Smart Pointer Usage", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md69", null ],
          [ "Memory Pool for Components", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md70", null ]
        ] ],
        [ "CPU Optimization", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md71", [
          [ "Data-Oriented Design", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md72", null ],
          [ "Branch Prediction Optimization", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md73", null ]
        ] ],
        [ "Profiling Integration", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md74", null ]
      ] ],
      [ "Extension Points", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md76", [
        [ "Custom Component Types", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md77", [
          [ "Implementing ISerializable", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md78", null ],
          [ "Component Validation", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md79", null ]
        ] ],
        [ "System Extensions", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md80", [
          [ "Multi-threaded Systems", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md81", null ],
          [ "Event-Driven Systems", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md82", null ]
        ] ],
        [ "Registry Extensions", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md83", [
          [ "Component Queries", "dc/ddf/md_engine_2docs_2api-reference.html#autotoc_md84", null ]
        ] ]
      ] ]
    ] ],
    [ "Changelog", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html", [
      [ "[Unreleased]", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md86", [
        [ "Added", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md87", null ],
        [ "Changed", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md88", null ],
        [ "Fixed", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md89", null ]
      ] ],
      [ "[1.0.0] - 2024-12-19", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md90", [
        [ "Added", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md91", null ],
        [ "Technical Details", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md92", [
          [ "Architecture Highlights", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md93", null ],
          [ "Graphics System", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md94", null ],
          [ "Input System", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md95", null ],
          [ "AI Framework", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md96", null ]
        ] ],
        [ "Performance Characteristics", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md97", null ],
        [ "Platform Support", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md98", null ],
        [ "Dependencies", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md99", null ],
        [ "Known Limitations", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md100", null ]
      ] ],
      [ "[0.9.0] - 2024-12-18", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md101", [
        [ "Added", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md102", null ],
        [ "Technical Foundation", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md103", null ]
      ] ],
      [ "[0.1.0] - 2024-12-15", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md104", [
        [ "Added", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md105", null ]
      ] ],
      [ "Version Numbering", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md107", [
        [ "Development Phases", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md108", null ]
      ] ],
      [ "Release Process", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md109", [
        [ "Release Checklist", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md110", null ],
        [ "Backwards Compatibility", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md111", null ],
        [ "Migration Guides", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md112", [
          [ "Migrating from 0.x to 1.0", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md113", null ]
        ] ]
      ] ],
      [ "Support", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md114", [
        [ "Version Support Policy", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md115", null ],
        [ "End of Life", "d0/d7e/md_engine_2docs_2_c_h_a_n_g_e_l_o_g.html#autotoc_md116", null ]
      ] ]
    ] ],
    [ "Contributing Guidelines", "d6/d14/md_engine_2docs_2contributing.html", [
      [ "Table of Contents", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md119", null ],
      [ "Code of Conduct", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md121", [
        [ "Our Pledge", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md122", null ],
        [ "Expected Behavior", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md123", null ],
        [ "Unacceptable Behavior", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md124", null ]
      ] ],
      [ "Getting Started", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md126", [
        [ "Prerequisites", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md127", null ],
        [ "Development Environment Setup", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md128", null ]
      ] ],
      [ "Development Workflow", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md130", [
        [ "Branch Strategy", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md131", null ],
        [ "Workflow Steps", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md132", null ],
        [ "Commit Message Format", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md133", null ]
      ] ],
      [ "Coding Standards", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md135", [
        [ "Language Standard", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md136", null ],
        [ "Naming Conventions", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md137", [
          [ "Classes and Structs", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md138", null ],
          [ "Functions and Variables", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md139", null ],
          [ "Files", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md140", null ],
          [ "Private Members", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md141", null ]
        ] ],
        [ "Code Organization", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md142", [
          [ "Header Structure", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md143", null ],
          [ "Source Structure", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md144", null ]
        ] ],
        [ "Memory Management", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md145", [
          [ "Prefer Smart Pointers", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md146", null ],
          [ "RAII Principles", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md147", null ]
        ] ],
        [ "Error Handling", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md148", [
          [ "Use Exceptions for Exceptional Cases", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md149", null ],
          [ "Use Optional for Expected Failures", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md150", null ]
        ] ],
        [ "Performance Guidelines", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md151", [
          [ "Prefer Const References", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md152", null ],
          [ "Use Move Semantics", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md153", null ],
          [ "Cache-Friendly Patterns", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md154", null ]
        ] ]
      ] ],
      [ "Testing Guidelines", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md156", [
        [ "Unit Testing", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md157", null ],
        [ "Integration Testing", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md158", null ],
        [ "Performance Testing", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md159", null ]
      ] ],
      [ "Documentation Requirements", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md161", [
        [ "Doxygen Comments", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md162", null ],
        [ "README Updates", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md163", null ],
        [ "Architecture Documentation", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md164", null ]
      ] ],
      [ "Pull Request Process", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md166", [
        [ "Before Submitting", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md167", null ],
        [ "PR Template", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md168", null ],
        [ "Review Process", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md169", null ],
        [ "Review Criteria", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md170", null ]
      ] ],
      [ "Issue Reporting", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md172", [
        [ "Bug Reports", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md173", null ],
        [ "Feature Requests", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md174", null ],
        [ "Priority Labels", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md175", null ]
      ] ],
      [ "Communication", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md177", [
        [ "Discord/Slack Channels", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md178", null ],
        [ "Code Review Etiquette", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md179", [
          [ "As a Reviewer:", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md180", null ],
          [ "As an Author:", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md181", null ]
        ] ],
        [ "Example Review Comments", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md182", null ]
      ] ],
      [ "Recognition", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md184", null ],
      [ "Getting Help", "d6/d14/md_engine_2docs_2contributing.html#autotoc_md185", null ]
    ] ],
    [ "R-Type Network Protocol Specification", "d1/dd2/md_engine_2docs_2protocol.html", [
      [ "Table of Contents", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md215", null ],
      [ "Introduction", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md217", [
        [ "Design Goals", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md218", null ],
        [ "Protocol Characteristics", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md219", null ]
      ] ],
      [ "Protocol Overview", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md221", [
        [ "Communication Model", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md222", null ],
        [ "Reliability Layers", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md223", null ]
      ] ],
      [ "Message Format", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md225", [
        [ "Packet Structure", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md226", null ],
        [ "Header Fields", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md227", null ],
        [ "Flag Bits", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md228", null ]
      ] ],
      [ "Message Types", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md230", [
        [ "Connection Messages", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md231", [
          [ "HELLO (0x01)", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md232", null ],
          [ "WELCOME (0x02)", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md233", null ],
          [ "GOODBYE (0x03)", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md234", null ]
        ] ],
        [ "Game Input Messages", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md235", [
          [ "INPUT (0x10)", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md236", null ]
        ] ],
        [ "Game State Messages", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md237", [
          [ "GAME_STATE (0x20)", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md238", null ],
          [ "ENTITY_UPDATE (0x21)", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md239", null ]
        ] ],
        [ "Game Event Messages", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md240", [
          [ "ENTITY_SPAWN (0x30)", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md241", null ],
          [ "ENTITY_DESTROY (0x31)", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md242", null ],
          [ "SCORE_UPDATE (0x32)", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md243", null ]
        ] ],
        [ "Control Messages", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md244", [
          [ "PING (0x40)", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md245", null ],
          [ "PONG (0x41)", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md246", null ],
          [ "ACK (0x42)", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md247", null ]
        ] ]
      ] ],
      [ "Connection Management", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md249", [
        [ "Connection Establishment", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md250", null ],
        [ "Heartbeat Mechanism", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md251", null ],
        [ "Graceful Disconnection", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md252", null ]
      ] ],
      [ "Game State Synchronization", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md254", [
        [ "Client-Side Prediction", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md255", null ],
        [ "Server Authority", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md256", null ],
        [ "Delta Compression", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md257", null ]
      ] ],
      [ "Error Handling", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md259", [
        [ "Packet Validation", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md260", null ],
        [ "Error Codes", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md261", null ],
        [ "Timeout Handling", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md262", null ]
      ] ],
      [ "Security Considerations", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md264", [
        [ "Anti-Cheat Measures", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md265", null ],
        [ "Input Validation", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md266", null ],
        [ "DoS Protection", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md267", null ]
      ] ],
      [ "Implementation Guidelines", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md269", [
        [ "Client Implementation", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md270", null ],
        [ "Server Implementation", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md271", null ],
        [ "Message Serialization", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md272", null ],
        [ "Threading Considerations", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md273", null ],
        [ "Performance Optimization", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md274", null ]
      ] ],
      [ "Example Implementation", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md276", [
        [ "Basic Client", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md277", null ],
        [ "Message Handling", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md278", null ]
      ] ],
      [ "Conclusion", "d1/dd2/md_engine_2docs_2protocol.html#autotoc_md280", null ]
    ] ],
    [ "Quick Start Guide", "d8/de3/md_engine_2docs_2quick-start.html", [
      [ "Table of Contents", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md282", null ],
      [ "Prerequisites", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md284", [
        [ "System Requirements", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md285", null ],
        [ "Required Tools", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md286", null ]
      ] ],
      [ "Installation", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md288", [
        [ "1. Clone the Repository", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md289", null ],
        [ "2. Build the Engine", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md290", null ],
        [ "3. Verify Installation", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md291", null ]
      ] ],
      [ "Your First Component", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md293", [
        [ "1. Create the Header File", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md294", null ],
        [ "2. Create the Implementation", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md295", null ],
        [ "3. Update CMakeLists.txt", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md296", null ],
        [ "4. Build and Test", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md297", null ]
      ] ],
      [ "Your First System", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md299", [
        [ "1. Create the Header File", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md300", null ],
        [ "2. Create the Implementation", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md301", null ],
        [ "3. Update Build Configuration", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md302", null ]
      ] ],
      [ "Testing Your Code", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md304", [
        [ "1. Create a Test File", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md305", null ],
        [ "2. Compile and Run", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md306", null ]
      ] ],
      [ "Next Steps", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md308", [
        [ "1. Explore Existing Components", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md309", null ],
        [ "2. Create Advanced Components", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md310", null ],
        [ "3. Build Interactive Systems", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md311", null ],
        [ "4. Integrate with SFML", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md312", null ],
        [ "5. Study the Test Application", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md313", null ],
        [ "6. Read the Documentation", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md314", null ],
        [ "7. Performance Optimization", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md315", null ],
        [ "8. Join the Community", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md316", null ]
      ] ],
      [ "Common Issues", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md318", [
        [ "Build Errors", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md319", null ],
        [ "Runtime Errors", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md320", null ],
        [ "Performance Issues", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md321", null ]
      ] ],
      [ "Getting Help", "d8/de3/md_engine_2docs_2quick-start.html#autotoc_md322", null ]
    ] ],
    [ "Technical Study and Comparative Analysis", "de/d23/md_engine_2docs_2technical-study.html", [
      [ "Executive Summary", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md324", null ],
      [ "Table of Contents", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md325", null ],
      [ "Programming Language Analysis", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md327", [
        [ "C++ vs Alternatives", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md328", null ]
      ] ],
      [ "Architecture Pattern Comparison", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md330", [
        [ "ECS vs Traditional Architectures", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md331", [
          [ "Entity Component System (ECS)", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md332", null ],
          [ "Object-Oriented Inheritance", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md333", null ],
          [ "Component-Based (Non-ECS)", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md334", null ]
        ] ],
        [ "Decision Matrix", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md335", null ]
      ] ],
      [ "Graphics Library Evaluation", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md337", [
        [ "SFML vs Alternatives", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md338", [
          [ "Simple and Fast Multimedia Library (SFML)", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md339", null ],
          [ "Alternatives Analysis", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md340", null ]
        ] ]
      ] ],
      [ "Networking Technology Study", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md342", [
        [ "Protocol Comparison", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md343", [
          [ "UDP vs TCP", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md344", null ]
        ] ],
        [ "Network Architecture Patterns", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md345", [
          [ "Client-Server vs Peer-to-Peer", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md346", null ]
        ] ],
        [ "Serialization Methods", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md347", null ]
      ] ],
      [ "Data Structures and Algorithms", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md349", [
        [ "Component Storage", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md350", [
          [ "Array of Structures vs Structure of Arrays", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md351", null ]
        ] ],
        [ "Entity Lookup", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md352", [
          [ "Hash Map vs Vector with Sparse Data", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md353", null ]
        ] ],
        [ "Collision Detection", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md354", [
          [ "Spatial Partitioning Algorithms", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md355", null ]
        ] ]
      ] ],
      [ "Storage Solutions", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md357", [
        [ "Configuration Storage", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md358", [
          [ "JSON vs YAML vs Binary", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md359", null ]
        ] ],
        [ "Save Data", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md360", [
          [ "File Formats", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md361", null ]
        ] ]
      ] ],
      [ "Security Considerations", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md363", [
        [ "Network Security", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md364", [
          [ "Attack Vectors", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md365", null ],
          [ "Mitigation Strategies", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md366", null ]
        ] ],
        [ "Memory Safety", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md367", [
          [ "Buffer Overflow Prevention", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md368", null ]
        ] ],
        [ "Anti-Cheat Measures", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md369", [
          [ "Server-Side Validation", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md370", null ],
          [ "Statistical Analysis", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md371", null ]
        ] ],
        [ "Long-term Security Monitoring", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md372", [
          [ "Logging and Auditing", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md373", null ],
          [ "Update Strategy", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md374", null ]
        ] ]
      ] ],
      [ "Conclusion", "de/d23/md_engine_2docs_2technical-study.html#autotoc_md376", null ]
    ] ],
    [ "Documentation Client R-Type", "d8/d3d/md_docs_2client__documentation.html", [
      [ "Présentation", "d8/d3d/md_docs_2client__documentation.html#autotoc_md394", null ],
      [ "Structure du dossier client", "d8/d3d/md_docs_2client__documentation.html#autotoc_md395", null ],
      [ "Fonctionnalités principales", "d8/d3d/md_docs_2client__documentation.html#autotoc_md396", [
        [ "Rendu graphique", "d8/d3d/md_docs_2client__documentation.html#autotoc_md397", null ],
        [ "Audio", "d8/d3d/md_docs_2client__documentation.html#autotoc_md398", null ],
        [ "Réseau", "d8/d3d/md_docs_2client__documentation.html#autotoc_md399", null ],
        [ "Entrées", "d8/d3d/md_docs_2client__documentation.html#autotoc_md400", null ],
        [ "Snapshots", "d8/d3d/md_docs_2client__documentation.html#autotoc_md401", null ],
        [ "Simulation locale", "d8/d3d/md_docs_2client__documentation.html#autotoc_md402", null ]
      ] ],
      [ "Compilation et exécution", "d8/d3d/md_docs_2client__documentation.html#autotoc_md403", [
        [ "Prérequis", "d8/d3d/md_docs_2client__documentation.html#autotoc_md404", null ],
        [ "Installation des dépendances", "d8/d3d/md_docs_2client__documentation.html#autotoc_md405", null ],
        [ "Compilation", "d8/d3d/md_docs_2client__documentation.html#autotoc_md406", null ],
        [ "Exécution", "d8/d3d/md_docs_2client__documentation.html#autotoc_md407", null ]
      ] ],
      [ "Contrôles en jeu", "d8/d3d/md_docs_2client__documentation.html#autotoc_md408", [
        [ "Contrôles de base", "d8/d3d/md_docs_2client__documentation.html#autotoc_md409", null ]
      ] ],
      [ "Architecture technique", "d8/d3d/md_docs_2client__documentation.html#autotoc_md410", [
        [ "Flux d'exécution", "d8/d3d/md_docs_2client__documentation.html#autotoc_md411", null ],
        [ "Composants principaux", "d8/d3d/md_docs_2client__documentation.html#autotoc_md412", [
          [ "GuiApp", "d8/d3d/md_docs_2client__documentation.html#autotoc_md413", null ],
          [ "Network", "d8/d3d/md_docs_2client__documentation.html#autotoc_md414", null ],
          [ "SnapshotParser", "d8/d3d/md_docs_2client__documentation.html#autotoc_md415", null ],
          [ "SpriteAnimation", "d8/d3d/md_docs_2client__documentation.html#autotoc_md416", null ]
        ] ]
      ] ],
      [ "Mode simulation", "d8/d3d/md_docs_2client__documentation.html#autotoc_md417", null ],
      [ "Outils de développement", "d8/d3d/md_docs_2client__documentation.html#autotoc_md418", [
        [ "send_snapshot", "d8/d3d/md_docs_2client__documentation.html#autotoc_md419", null ]
      ] ],
      [ "Format des snapshots", "d8/d3d/md_docs_2client__documentation.html#autotoc_md420", [
        [ "En-tête", "d8/d3d/md_docs_2client__documentation.html#autotoc_md421", null ],
        [ "Corps", "d8/d3d/md_docs_2client__documentation.html#autotoc_md422", [
          [ "PlayerSnapshot", "d8/d3d/md_docs_2client__documentation.html#autotoc_md423", null ],
          [ "EnemySnapshot", "d8/d3d/md_docs_2client__documentation.html#autotoc_md424", null ],
          [ "ProjectileSnapshot", "d8/d3d/md_docs_2client__documentation.html#autotoc_md425", null ],
          [ "PowerUpSnapshot", "d8/d3d/md_docs_2client__documentation.html#autotoc_md426", null ]
        ] ],
        [ "Exemple de désérialisation", "d8/d3d/md_docs_2client__documentation.html#autotoc_md427", null ]
      ] ],
      [ "Dépannage", "d8/d3d/md_docs_2client__documentation.html#autotoc_md428", [
        [ "Problèmes courants", "d8/d3d/md_docs_2client__documentation.html#autotoc_md429", [
          [ "Erreurs de compilation", "d8/d3d/md_docs_2client__documentation.html#autotoc_md430", null ],
          [ "Erreurs d'exécution", "d8/d3d/md_docs_2client__documentation.html#autotoc_md431", null ]
        ] ],
        [ "Solutions avancées", "d8/d3d/md_docs_2client__documentation.html#autotoc_md432", [
          [ "Débogage réseau", "d8/d3d/md_docs_2client__documentation.html#autotoc_md433", null ],
          [ "Profilage des performances", "d8/d3d/md_docs_2client__documentation.html#autotoc_md434", null ]
        ] ]
      ] ],
      [ "Contribuer au développement", "d8/d3d/md_docs_2client__documentation.html#autotoc_md435", [
        [ "Modifier la simulation", "d8/d3d/md_docs_2client__documentation.html#autotoc_md436", null ],
        [ "Ajouter de nouveaux types d'entités", "d8/d3d/md_docs_2client__documentation.html#autotoc_md437", null ],
        [ "Bonnes pratiques", "d8/d3d/md_docs_2client__documentation.html#autotoc_md438", null ]
      ] ],
      [ "Ressources additionnelles", "d8/d3d/md_docs_2client__documentation.html#autotoc_md439", [
        [ "Documentation SFML", "d8/d3d/md_docs_2client__documentation.html#autotoc_md440", null ],
        [ "Outils recommandés", "d8/d3d/md_docs_2client__documentation.html#autotoc_md441", null ],
        [ "Références", "d8/d3d/md_docs_2client__documentation.html#autotoc_md442", null ]
      ] ]
    ] ],
    [ "RFC – Protocole réseau R-Type", "d9/d00/md_docs_2_r_f_c.html", [
      [ "1. Introduction", "d9/d00/md_docs_2_r_f_c.html#autotoc_md446", null ],
      [ "2. Types de messages", "d9/d00/md_docs_2_r_f_c.html#autotoc_md447", null ],
      [ "3. Format des paquets", "d9/d00/md_docs_2_r_f_c.html#autotoc_md448", null ],
      [ "4. Spécification des principaux messages", "d9/d00/md_docs_2_r_f_c.html#autotoc_md449", [
        [ "CONNECT", "d9/d00/md_docs_2_r_f_c.html#autotoc_md450", null ],
        [ "ACK", "d9/d00/md_docs_2_r_f_c.html#autotoc_md451", null ],
        [ "SNAPSHOT", "d9/d00/md_docs_2_r_f_c.html#autotoc_md452", null ],
        [ "ACTION", "d9/d00/md_docs_2_r_f_c.html#autotoc_md453", null ],
        [ "ERROR", "d9/d00/md_docs_2_r_f_c.html#autotoc_md454", null ]
      ] ],
      [ "5. Séquence d’échange typique", "d9/d00/md_docs_2_r_f_c.html#autotoc_md455", null ],
      [ "6. Gestion des erreurs", "d9/d00/md_docs_2_r_f_c.html#autotoc_md456", null ],
      [ "7. Évolutions", "d9/d00/md_docs_2_r_f_c.html#autotoc_md457", null ]
    ] ],
    [ "Namespaces", "namespaces.html", [
      [ "Namespace List", "namespaces.html", "namespaces_dup" ],
      [ "Namespace Members", "namespacemembers.html", [
        [ "All", "namespacemembers.html", null ],
        [ "Functions", "namespacemembers_func.html", null ],
        [ "Enumerations", "namespacemembers_enum.html", null ]
      ] ]
    ] ],
    [ "Classes", "annotated.html", [
      [ "Class List", "annotated.html", "annotated_dup" ],
      [ "Class Index", "classes.html", null ],
      [ "Class Hierarchy", "hierarchy.html", "hierarchy" ],
      [ "Class Members", "functions.html", [
        [ "All", "functions.html", "functions_dup" ],
        [ "Functions", "functions_func.html", "functions_func" ],
        [ "Variables", "functions_vars.html", "functions_vars" ],
        [ "Typedefs", "functions_type.html", null ],
        [ "Related Symbols", "functions_rela.html", null ]
      ] ]
    ] ],
    [ "Files", "files.html", [
      [ "File List", "files.html", "files_dup" ],
      [ "File Members", "globals.html", [
        [ "All", "globals.html", null ],
        [ "Functions", "globals_func.html", null ],
        [ "Variables", "globals_vars.html", null ],
        [ "Typedefs", "globals_type.html", null ],
        [ "Enumerations", "globals_enum.html", null ],
        [ "Macros", "globals_defs.html", null ]
      ] ]
    ] ]
  ] ]
];

var NAVTREEINDEX =
[
"annotated.html",
"d2/dfb/_net_message_8hpp.html#a1bc3ccf4d567ca83c993c3aaa8124904aa84cc046d48610b05c21fd3670d0c829",
"d6/dcc/class_protocol.html#a5a5359f9566fc47d5758dd247e71668a",
"da/d58/_snapshot_parser_8hpp.html",
"dd/d87/class_game_state.html#a9867998b760d657bd7beb6deed44aed1",
"functions_n.html"
];

var SYNCONMSG = 'click to disable panel synchronization';
var SYNCOFFMSG = 'click to enable panel synchronization';
var LISTOFALLMEMBERS = 'List of all members';