package hw4;

import java.util.*;

public class GraphWrapper {
	
	/** makes an instance of a Graph**/
	private Graph<String, String> graph;
	
	/**
	@effects makes a new instance of Graph
	**/
    public GraphWrapper() {
    	this.graph = new Graph<String, String>();
    }
    
    /** 
    @requires nodeData != null
    @param nodeData, node to add
    @modifies graph, where the node and edge data is stored
    @effects creates a new node, nodeData, by calling the similar function in Graph.java
    **/
    public void addNode(String nodeData) {
    	graph.addNode(nodeData);
    }
    
    /** 
    @requires parentNode != null
    @requires childNode != null
    @requires edgeLabel != null
    @param parentNode, node where the edge starts from
    @param childNode, node where the edge ends
    @param edgeLabel, label of the edge
    @modifies graph, where the node and edge data is stored
    @effects creates a new edge by calling the similar function in Graph.java
    **/
    public void addEdge(String parentNode, String childNode, String edgeLabel) {
    	graph.addEdge(parentNode, childNode, edgeLabel);  	
    }

    /**
    @return an iterator from Graph.java that starts at the lexicographical start of a list of nodes
    **/
    public Iterator<String> listNodes() {
    	Iterator<String> nodeIterator = graph.listNodes();
    	return nodeIterator;
    }
    
    /**
    @requires parentNode != null
    @param parentNode, the starting node of the edges to list
    @return an iterator from Graph.java that starts at the lexicographical start of a list of edges
    **/
    public Iterator<String> listChildren(String parentNode) {
        Iterator<String> childIterator = graph.listChildren(parentNode);
        return childIterator;
    }
}
