package hw7;

import java.util.*;

public class CampusPaths {
	
	
	private static HashSet<String> buildingSet = new HashSet<>();
	private static HashMap<String, ArrayList<String>> buildings = new HashMap<>();
	private static HashMap<ArrayList<String>,ArrayList<String>> paths = new HashMap<>();
	private static HashSet<String> IDs = new HashSet<>();
	
	
	
	/**
	 * @param args
	 * @requires args != null and be of type String[]
	 * @effects runs through the commands
	 */
    public static void main(String[] args) {
        createNewGraph(buildingSet, buildings, paths, IDs);
        Scanner input = new Scanner(System.in);
        while (input.hasNextLine()) {
            String command = input.nextLine();
            switch (command) {
                case "b":
                    System.out.print(listBuildings(buildings));
                    break;
                case "r":
                    System.out.print("First building id/name, followed by Enter: ");
                    if (!input.hasNextLine()) return;
                    String start = input.nextLine();
                    System.out.print("Second building id/name, followed by Enter: ");
                    if (!input.hasNextLine()) return;
                    String dest = input.nextLine();
                    System.out.println(findPath(buildings, paths, start, dest, IDs, buildingSet));
                    break;
                case "q":
                    return;
                case "m":
                    System.out.println("b lists all buildings");
                    System.out.println("r prints directions for the shortest route between any two buildings");
                    System.out.println("q quits the program");
                    System.out.println("m prints a menu of all commands");
                    break;
                case "ping":
                    System.out.println("pong");
                    break;
                case "credits":
                    System.out.println("Special thanks to:");
                    System.out.println("Chris Roe");
                    System.out.println("Kuzmin");
                    System.out.println("and viewers like you, thank you :)");
                    break;
                default:
                    System.out.println("Unknown option");
            }
        }
    }

	public static HashMap<String, ArrayList<String>> getBuildings() {
		return buildings;
		
	}
	
	public static HashMap<ArrayList<String>,ArrayList<String>> getPaths() {
		return paths;
		
	}
	
	
	/**
	 * @param buildings
	 * @requires buildings != null and be of type HashMap<String, ArrayList<String>>
	 * @effects creates a list of buildings to be printed
	 * @return string of buildings
	 */
	//call listBuildings
	public static String listBuildings(HashMap<String, ArrayList<String>> buildings) { 
		
		return CampusFunctions.listBuildings(buildings);
		
	}
	
	/**
	 * @param buildings
	 * @param paths
	 * @param Part1
	 * @param Part2
	 * @param IDs
	 * @param buildingList
	 * @requires buildings != null and be of type HashMap<String, ArrayList<String>>
	 * @requires paths != null and be of type HashMap<ArrayList<String>,ArrayList<String>>
	 * @requires Part1 != null and be of type String
	 * @requires Part2 != null and be of type String
	 * @requires IDs != null and be of type HashSet<String>
	 * @requires buildingList != null and be of type HashSet<String>
	 * @effects finds a path between Part1 and Part2 or prints out exceptions otherwise
	 * @return String that is a path from Part1 to Part2, or indicating otherwise
	 */
	//call findPath
	public static String findPath(HashMap<String, ArrayList<String>> buildings, HashMap<ArrayList<String>,ArrayList<String>> paths, String Part1, String Part2, HashSet<String> IDs, HashSet<String> buildingList) {
		return CampusFunctions.findPath(buildings, paths, Part1, Part2, IDs, buildingList);
	}
	
	/**
	 * @param buildingSet
	 * @param buildings
	 * @param paths
	 * @param IDs
	 * @requires buildingSet != null and be of type HashSet<String>
	 * @requires buildings != null and be of type HashMap<String, ArrayList<String>>
	 * @requires paths != null and be of type HashMap<ArrayList<String>,ArrayList<String>>
	 * @requires IDs != null and be of type HashSet<String>
	 * @effects creates a graph
	 */
	//call createNewGraph
	public static void createNewGraph(HashSet<String> buildingSet, HashMap<String, ArrayList<String>> buildings, HashMap<ArrayList<String>,ArrayList<String>> paths, HashSet<String> IDs) {
		CampusFunctions.createNewGraph(buildingSet, buildings,paths, IDs);
	}
		
}
