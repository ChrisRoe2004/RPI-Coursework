package hw5;

import java.util.*;
import java.io.*;
import hw4.*;

public class ProfessorPaths {
	
	
	//instantiates the graph
	private Graph<String,String> graph = new Graph<String, String>();
	
	/**
	@param filename		A String of the path to a "CSV" file that contains the "professor","course" pairs
	@requires filename != null and be a String
	@requires Graph graph to be instantiated
	@modifies graph
	@effects creates a new Graph graph with the data from filename
	@throws nothing, but catches an IOException from ProfessorParser.readData()
	@returns none
	**/
	//creates a new Graph graph and puts in the data from the file using ProfessorParser.readData()
	public void createNewGraph(String filename) {
	    try {
	    	
	    	//reset Graph graph
	    	graph = new Graph<String,String>();
	    	
	    	//create the Set<String> and Map<String, Set<String>> needed for ProfessorParser.readData()
	    	//and will be used for making the Graph graph
	        Set<String> allProfessors = new HashSet<>();
	        Map<String, Set<String>> classProfessors = new HashMap<>();
	        ProfessorParser.readData(filename, classProfessors, allProfessors);
	        
	        // Add all professors as nodes in the graph
	        for (String professor : allProfessors) {
	            graph.addNode(professor);
	        }
	        
	        // Iterate over each class (key) and its set of professors (value)
	        for (Map.Entry<String, Set<String>> entry : classProfessors.entrySet()) {
	            String className = entry.getKey();
	            Set<String> professorsInClass = entry.getValue();
	            
	            // Create edges between all pairs of professors within the same class
	            for (String professor1 : professorsInClass) {
	                for (String professor2 : professorsInClass) {
	                	
	                    // Avoid creating self-edges
	                    if (!professor1.equals(professor2)) {
	                    	
	                        // Create an edge between professor1 and professor2 for the current class
	                        graph.addEdge(professor1, professor2, className);
	                    }
	                }
	            }
	        }
	    } 
	    catch (IOException e) {
	    	
	    	//print out an IOException if needed
	        System.out.println(e);
	    }
	}
	
	/**
	@param node1		a String of the first professor/node, will be the start
	@requires node1 != null and be a String
	@requires node2 != null and be a String
	@modifies nothing
	@effects checks if the nodes provided exist and does a BFS search of paths from node1 to node2
	@throws nothing
	@return a String of the path if it exists, "no path found\n" if it doesnt, or various statements if 
	there is an issue with the nodes provided
	**/
	//find the path (if possible) via a BFS
	public String findPath(String node1, String node2) {
        boolean startFound = graph.containsNode(node1);
        boolean endFound = graph.containsNode(node2);
        StringBuilder output = new StringBuilder();
        if (!startFound) {
            output.append("unknown professor ").append(node1).append("\n");
        }
        if (!endFound && !node1.equals(node2)) {
            output.append("unknown professor ").append(node2).append("\n");
        }
        if (!startFound || !endFound) return output.toString();

        output.append("path from ").append(node1).append(" to ").append(node2).append(":\n");
        Queue<String> queue = new ArrayDeque<>();
        Map<String, String> previous = new HashMap<>();
        Map<String, String> courses = new HashMap<>();
        queue.add(node1);
        previous.put(node1, null);

        while (!queue.isEmpty()) {
            String current = queue.remove();
            if (current.equals(node2)) {
                LinkedList<String> route = new LinkedList<>();
                for (String node = node2; node != null; node = previous.get(node)) {
                    route.addFirst(node);
                }
                for (int i = 1; i < route.size(); i++) {
                    output.append(route.get(i-1)).append(" to ").append(route.get(i))
                            .append(" via ").append(courses.get(route.get(i))).append("\n");
                }
                return output.toString();
            }

            List<Edge<String,String>> edges = new ArrayList<>(graph.outgoingEdges(current));
            edges.sort(Comparator.comparing(Edge<String,String>::getNode)
                    .thenComparing(Edge::getEdgeLabel));
            for (Edge<String,String> edge : edges) {
                String child = edge.getNode();
                if (!previous.containsKey(child)) {
                    previous.put(child, current);
                    courses.put(child, edge.getEdgeLabel());
                    queue.add(child);
                }
            }
        }
        return output.append("no path found\n").toString();
    }
}
