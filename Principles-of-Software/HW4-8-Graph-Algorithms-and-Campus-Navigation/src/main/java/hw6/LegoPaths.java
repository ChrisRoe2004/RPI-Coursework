package hw6;

import java.io.IOException;

import java.util.*;

import hw4.*;

public class LegoPaths {
	
	//create the graph
	private Graph<String,Double> graph = new Graph<String, Double>();
	
	/**
	@param filename		A String of the path to a "CSV" file that contains the "part","set" pairs
	@requires filename != null and be a String
	@requires Graph graph to be instantiated and <String, Double>
	@modifies graph
	@effects creates a new Graph graph with the data from filename
	@throws nothing, but catches an IOException from LegoParser.readData()
	@returns none
	**/
	public void createNewGraph(String filename) {
		
		try {
			
	    	//reset Graph graph
	    	graph = new Graph<String,Double>();
	    	
	    	//create the Set<String>, HashMap<String, Set<String>>, 
	    	//and HashMap<ArrayList<String>,Double> needed fo LegoParser.readData()
	    	//and will be used for making the Graph graph
	        Set<String> allPieces = new HashSet<>();
	        HashMap<String, Set<String>> setPieces = new HashMap<>();
	        HashMap<ArrayList<String>,Double> weightMap = new HashMap<>();

	        //parse it
	        LegoParser.readData(filename, setPieces, allPieces, weightMap);

	        // Add all pieces as nodes in the graph
	        for (String piece : allPieces) {
	        	
	            graph.addNode(piece);
	            
	        }
	        //add all the edges
	        for (ArrayList<String> map : weightMap.keySet()) {
	        	
	        	graph.addEdge(map.get(0), map.get(1), 1/weightMap.get(map));
	        	
	        }
	    } 
	    catch (IOException e) {
	    	
	    	//print out an IOException if needed
	        System.out.println(e);
	        
	    }
	}
	
	/**
	@param PART1		a String of the first professor/node, will be the start
	@param PART2		a String of the first professor/node, will be the start
	@requires PART1 != null and be a String
	@requires PART2 != null and be a String
	@modifies nothing
	@effects checks if the nodes provided exist and does a Dijkstra algorithm of paths from PART1 to PART2
	@throws nothing
	@return a String of the path if it exists, "no path found\n" if it doesn't, or various statements if 
	there is an issue with the nodes provided
	**/
	
    public String findPath(String PART1, String PART2) {
        if (!graph.containsNode(PART1)) {
            return "unknown part " + PART1 + "\n" +
                    (!graph.containsNode(PART2) && !PART2.equals(PART1)
                     ? "unknown part " + PART2 + "\n" : "");
        }
        if (!graph.containsNode(PART2)) {
            return "unknown part " + PART2 + "\n";
        }

        StringBuilder output = new StringBuilder("path from " + PART1 + " to " + PART2 + ":\n");
        Route<String> route = shortestPath(graph, PART1, PART2);
        if (route == null) return output.append("no path found\n").toString();

        for (int i = 1; i < route.nodes().size(); i++) {
            output.append(route.nodes().get(i-1)).append(" to ").append(route.nodes().get(i))
                    .append(" with weight ").append(String.format(Locale.US, "%.3f", route.weights().get(i-1)))
                    .append("\n");
        }
        return output.append(String.format(Locale.US, "total cost: %.3f\n", route.cost())).toString();
    }

    /** A shortest path, with the ordered nodes, edge weights and total cost. */
    public record Route<N>(List<N> nodes, List<Double> weights, double cost) {
        public Route {
            nodes = List.copyOf(nodes);
            weights = List.copyOf(weights);
        }
    }

    private record Candidate<N>(N node, double cost) {}

    /** Dijkstra's algorithm for a directed graph with nonnegative edge weights. */
    public static <N> Route<N> shortestPath(Graph<N, Double> graph, N start, N dest) {
        if (!graph.containsNode(start) || !graph.containsNode(dest)) return null;

        Map<N, Double> distance = new HashMap<>();
        Map<N, N> previous = new HashMap<>();
        Map<N, Double> weights = new HashMap<>();
        PriorityQueue<Candidate<N>> active = new PriorityQueue<>(
                Comparator.<Candidate<N>>comparingDouble(Candidate::cost)
                        .thenComparing(candidate -> candidate.node().toString()));
        distance.put(start, 0.0);
        active.add(new Candidate<>(start, 0.0));

        while (!active.isEmpty()) {
            Candidate<N> current = active.remove();
            if (current.cost() > distance.get(current.node())) continue;

            if (current.node().equals(dest)) {
                LinkedList<N> nodes = new LinkedList<>();
                LinkedList<Double> edgeWeights = new LinkedList<>();
                N node = dest;
                while (!node.equals(start)) {
                    nodes.addFirst(node);
                    edgeWeights.addFirst(weights.get(node));
                    node = previous.get(node);
                }
                nodes.addFirst(start);
                return new Route<>(nodes, edgeWeights, current.cost());
            }

            for (Edge<N, Double> edge : graph.outgoingEdges(current.node())) {
                N child = edge.getNode();
                double weight = edge.getEdgeLabel();
                if (weight < 0 || !Double.isFinite(weight)) {
                    throw new IllegalArgumentException("Invalid edge weight: " + weight);
                }
                double cost = current.cost() + weight;
                if (cost < distance.getOrDefault(child, Double.POSITIVE_INFINITY)) {
                    distance.put(child, cost);
                    previous.put(child, current.node());
                    weights.put(child, weight);
                    active.add(new Candidate<>(child, cost));
                }
            }
        }
        return null;
    }
}
