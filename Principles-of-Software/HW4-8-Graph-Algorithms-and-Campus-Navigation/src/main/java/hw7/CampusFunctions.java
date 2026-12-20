package hw7;

import java.io.IOException;
import java.io.UncheckedIOException;
import java.util.*;
import hw4.Graph;
import hw6.LegoPaths;
import hw6.LegoPaths.Route;

public class CampusFunctions {

	/**
	 * 
	 * @param buildings
	 * @requires buildings != null and be of type HashMap<String, ArrayList<String>>
	 * @effects creates a list of buildings to be printed
	 * @return string of buildings
	 */
	//list buildings
	public static String listBuildings(HashMap<String, ArrayList<String>> buildings) {
		
		//create list for the final string
		ArrayList<String> listOfBuildings = new ArrayList<String>();
		
		//create the final string
		String outputString = "";
		
		//go through all builings
		for (String id : buildings.keySet()) {
			
			//exclude intersections
			if (!buildings.get(id).get(0).equals("")) {
				String tempString = buildings.get(id).get(0) + "," + id;
				
				//add
				listOfBuildings.add(tempString);
			}
		}
		
		//basic sort it 
		listOfBuildings.sort(null);
        
		//go through list and add to string
        for (String s : listOfBuildings) {
        	outputString += s + "\n";
        }
        
        //return string
        return outputString;
		
	}
	
    /** Resolve a named campus building by its ID or exact name. */
    public static String resolveBuilding(Map<String, ArrayList<String>> buildings, String name) {
        if (name == null || name.isEmpty()) return null;
        if (buildings.containsKey(name) && !buildings.get(name).get(0).isEmpty()) return name;
        for (String id : buildings.keySet()) {
            if (name.equals(buildings.get(id).get(0))) return id;
        }
        return null;
    }

    /** Find the shortest route between two node IDs, including intersections. */
    public static Route<String> findRoute(Map<String, ArrayList<String>> buildings,
            Map<ArrayList<String>, ArrayList<String>> paths, String start, String dest) {
        Graph<String, Double> graph = new Graph<>();
        for (String id : buildings.keySet()) graph.addNode(id);
        for (Map.Entry<ArrayList<String>, ArrayList<String>> entry : paths.entrySet()) {
            List<String> edge = entry.getKey();
            graph.addEdge(edge.get(0), edge.get(1), Double.parseDouble(entry.getValue().get(0)));
        }
        return LegoPaths.shortestPath(graph, start, dest);
    }

    /** Format a route using campus building names and compass directions. */
    public static String findPath(HashMap<String, ArrayList<String>> buildings,
            HashMap<ArrayList<String>, ArrayList<String>> paths, String Part1, String Part2,
            HashSet<String> IDs, HashSet<String> buildingList) {
        String start = resolveBuilding(buildings, Part1);
        String dest = resolveBuilding(buildings, Part2);
        if (start == null) {
            return "Unknown building: [" + Part1 + "]" +
                    (dest == null && !Part1.equals(Part2) ? "\nUnknown building: [" + Part2 + "]" : "");
        }
        if (dest == null) return "Unknown building: [" + Part2 + "]";

        String from = buildings.get(start).get(0);
        String to = buildings.get(dest).get(0);
        Route<String> route = findRoute(buildings, paths, start, dest);
        if (route == null) return "There is no path from " + from + " to " + to + ".";

        StringBuilder output = new StringBuilder("Path from " + from + " to " + to + ":\n");
        for (int i = 1; i < route.nodes().size(); i++) {
            String prev = route.nodes().get(i-1);
            String next = route.nodes().get(i);
            String name = buildings.get(next).get(0);
            if (name.isEmpty()) name = "Intersection " + next;
            String direction = paths.get(new ArrayList<>(List.of(prev, next))).get(1);
            output.append("\tWalk ").append(direction).append(" to (").append(name).append(")\n");
        }
        return output.append(String.format(Locale.US, "Total distance: %.3f pixel units.", route.cost())).toString();
    }

    /** Load the campus building and pathway data. */
    public static void createNewGraph(HashSet<String> buildingSet,
            HashMap<String, ArrayList<String>> buildings,
            HashMap<ArrayList<String>, ArrayList<String>> paths, HashSet<String> IDs) {
        buildingSet.clear();
        buildings.clear();
        paths.clear();
        IDs.clear();
        try {
            CampusParser.readData(buildings, buildingSet, paths, IDs);
        } catch (IOException e) {
            throw new UncheckedIOException("Unable to load campus map data", e);
        }
    }
}
