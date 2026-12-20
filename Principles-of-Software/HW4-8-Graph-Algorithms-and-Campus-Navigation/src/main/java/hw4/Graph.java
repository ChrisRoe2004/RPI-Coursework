package hw4;

import java.util.*;

/**
 * <b>Graph</b> represents a graph data structure consisting of nodes and edges.
 * Nodes are represented by unique objects of type N, and edges connect nodes with labels.
 * <p>
 * 
 * Examples of Graphs include an empty graph, a graph with nodes and edges,
 * and a graph with nodes but no edges.
 * 
 * A graph cannot have edges with non-existent nodes and no value can be null
 */

public class Graph<N,E> {

	// Abstraction Function
	// A Graph g is a Map where the keys are the nodes that have been added
	// (and removed if they have been removed) and the values are the edges.
	// The edges have to all have the same type and so do the nodes
	// The program has rhe ability to add nodes, add edges, list nodes, list children, 
	// count nodes, and count edges
	
	// Representation Invariant for every Graph g
	// nodeData != null
	// parentNode != null
	// childNode != null
	// edgeLabel != null
	
	
	
	/** makes a map to store the nodes and their edges**/
	private final Map<N, Set<Edge<N,E>>> graph;	
	
	/** 
	@effects Constructs a new Graph backed by a HashMap
	**/
    public Graph() {
        this.graph = new HashMap<N, Set<Edge<N,E>>>();
    }    
    
    /**
    @requires nodeData != null
    @param nodeData, to be used as the name of the node
    @modifies graph, where the node and edge data is stored
    @effects adds a new node to the graph
    **/
    public void addNode(N nodeData) {
        Objects.requireNonNull(nodeData);
    	
    	//check if the node doesn't already exists
    	if (!graph.containsKey(nodeData)) {
    		graph.put(nodeData, new HashSet<Edge<N,E>>());
    	}
    }  
    
    /** 
    @requires parentNode != null
  	@requires childNode != null
  	@requires edgeLabel != null
    @param parentNode, node where the edge starts from
    @param childNode, node where the edge goes to
    @param edgeLabel, weight for the edge
    @modifies graph, where the node and edge data is stored
    @effects creates an edge from parentNode to childNode with the edge label edgeLabel    
    **/
    public void addEdge(N parentNode, N childNode, E edgeLabel) {
        Objects.requireNonNull(parentNode);
        Objects.requireNonNull(childNode);
        Objects.requireNonNull(edgeLabel);
    	
    	//check if both the parent and child node exist
    	if (graph.containsKey(parentNode) && graph.containsKey(childNode)) {
    		Edge<N,E> tempEdge = new Edge<N,E>(childNode, edgeLabel);
    		Set<Edge<N,E>> edges = graph.get(parentNode);
    		if (!edges.contains(tempEdge)) {
    			edges.add(tempEdge);
    		}

    		
    	} 	
    }  
    
    /**  
    @return an iterator that starts at the beginning of a lexicographical order of nodes
    **/
    public Iterator<N> listNodes() {
    	List<N> nodes = new ArrayList<>(graph.keySet());
        nodes.sort(Comparator.comparing(Object::toString));
        return nodes.iterator();
    	
    }   
    /**
    @requires parentNode != null
    @param parentNode, node where the edges starts from
    @effects creates a new list so that the children can be displayed properly
    @return an iterator that starts at the beginning of a lexicographical order of edges
    **/
    public Iterator<String> listChildren(N parentNode) {
        List<String> children = new ArrayList<>();
        List<Edge<N, E>> edges = new ArrayList<>(outgoingEdges(parentNode));
        edges.sort(Comparator.comparing((Edge<N,E> e) -> e.getNode().toString())
                .thenComparing(e -> e.getEdgeLabel().toString()));
        for (Edge<N,E> edge : edges) {
            children.add(edge.getNode() + "(" + edge.getEdgeLabel() + ")");
        }
        return children.iterator();
    }

    public boolean containsNode(N node) {
        return graph.containsKey(node);
    }

    public Set<Edge<N,E>> outgoingEdges(N node) {
        return Collections.unmodifiableSet(graph.getOrDefault(node, Collections.emptySet()));
    }

    /**
    @return an integer of the total amount of nodes
    **/
    public int countNode() {
    	return graph.size();
    }
    
    /** 
    @return an integer of the total about of edges
    **/
    public int countEdge() {
        int edgeCount = 0;
        for (Set<Edge<N,E>> edges : graph.values()) {
            edgeCount += edges.size();
        }
        return edgeCount;
    } 
}


