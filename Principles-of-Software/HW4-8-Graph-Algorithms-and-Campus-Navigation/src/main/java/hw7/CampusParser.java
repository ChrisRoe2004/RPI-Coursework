package hw7;

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;
import java.util.*;

public class CampusParser {
	
	/**
	 * 
	 * @param buildings
	 * @param buildingSet
	 * @param paths
	 * @param IDSet
	 * @requires buildings != null and be of type HashMap<String, ArrayList<String>>
	 * @requires buildingSet != null and be of type HashSet<String>
	 * @requires paths != null and be of type HashMap<ArrayList<String>,ArrayList<String>>
	 * @requires IDSet != null and be of type HashSet<String>
	 * @throws IOException
	 */
	public static void readData(HashMap<String, ArrayList<String>> buildings, HashSet<String> buildingSet, HashMap<ArrayList<String>,ArrayList<String>> paths, HashSet<String> IDSet)
			throws IOException {
		
		
		
		//create the base variables and source strings
		ArrayList<String> tempList = new ArrayList<String>();
		ArrayList<String> tempList2 = new ArrayList<String>();
		String nodeFile = "data/RPI_map_data_Nodes.csv";
		String edgeFile = "data/RPI_map_data_Edges.csv";

		try (BufferedReader reader = new BufferedReader(new FileReader(nodeFile));
			BufferedReader reader2 = new BufferedReader(new FileReader(edgeFile));
			){
			
			//set the string line to null
			String line = null;

			//parser section for the nodes
			while ((line = reader.readLine()) != null) {
				int i = line.indexOf(',');
				
				if ((i == -1)) {
					throw new IOException("File " + nodeFile + " not a CSV (NAME,ID,X-COORD,Y-COORD) file.");
				}
				String name = line.substring(0, i);
				line = line.substring(i+1,line.length());
				i = line.indexOf(',');
				if ((i == -1)) {
					throw new IOException("File " + nodeFile + " not a CSV (NAME,ID,X-COORD,Y-COORD) file.");
				}
				String ID = line.substring(0,i);
				line = line.substring(i+1,line.length());
				i = line.indexOf(',');
				if ((i == -1)) {
					throw new IOException("File " + nodeFile + " not a CSV (NAME,ID,X-COORD,Y-COORD) file.");
				}
				String xCoord = line.substring(0,i);
				line = line.substring(i+1,line.length());
				String yCoord = line;
				
				
				//add all the info to a temp lsit
				tempList = new ArrayList<String>();
				tempList.add(name);
				tempList.add(xCoord);
				tempList.add(yCoord);
				
				//add the temp lisy to the buildings with an ID
				buildings.put(ID, tempList);

				//add the IDs to a set
				buildingSet.add(ID);
                IDSet.add(ID);

			}

			//set line to null once more
			line = null;
		
			//parsing section for the edges
			while ((line = reader2.readLine()) != null) {
				int i = line.indexOf(',');
				if ((i == -1)) {
					throw new IOException("File " + edgeFile + " not a CSV (ID1,ID2) file.");
				}
				
				String ID1 = line.substring(0,i);
				line = line.substring(i+1,line.length());
				String ID2 = line;
				
				
				//add the IDs to a tempList
				tempList = new ArrayList<String>();
				tempList.add(ID1);
				tempList.add(ID2);
	
				//get the values from the IDs
				double x1 = Double.valueOf(buildings.get(ID1).get(1));
				double y1 = Double.valueOf(buildings.get(ID1).get(2));
				double x2 = Double.valueOf(buildings.get(ID2).get(1));
				double y2 = Double.valueOf(buildings.get(ID2).get(2));
				
				//get the distance and angle
				String distance = Double.toString(Math.sqrt(Math.pow((x2-x1),2)+Math.pow((y2-y1),2)));
				double angle = Math.toDegrees(Math.atan2(y2-y1, x2-x1)) + 90;
				
				//make sure angle isnt < 0
				if (angle < 0) {
					angle += 360;
				}
				
				//get the direction from the angle
				tempList2 = new ArrayList<String>();
				tempList2.add(distance.toString());
				if (angle >= 337.5 || angle < 22.5) {
					tempList2.add("North");
				}
				else if (angle >= 22.5 && angle < 67.5) {
					tempList2.add("NorthEast");
				}
				else if (angle >= 67.5 && angle < 112.5) {
					tempList2.add("East");
				}
				else if (angle >= 112.5 && angle < 157.5) {
					tempList2.add("SouthEast");
				}
				else if (angle >= 157.5 && angle < 202.5) {
					tempList2.add("South");
				}
				else if (angle >= 202.5 && angle < 247.5) {
					tempList2.add("SouthWest");
				}
				else if (angle >= 247.5 && angle < 292.5) {
					tempList2.add("West");
				}
				else if (angle >= 292.5 && angle < 337.5) {
					tempList2.add("NorthWest");
				}
				paths.put(tempList, tempList2);
				
				//now the reverse
				
				//get the IDs
				tempList = new ArrayList<String>();
				tempList.add(ID2);
				tempList.add(ID1);
				
				//get the x and y values
				x1 = Double.valueOf(buildings.get(ID1).get(1));
				y1 = Double.valueOf(buildings.get(ID1).get(2));
				x2 = Double.valueOf(buildings.get(ID2).get(1));
				y2 = Double.valueOf(buildings.get(ID2).get(2));
				
				//calculate distance and angle
				distance = Double.toString(Math.sqrt(Math.pow((x2-x1),2)+Math.pow((y2-y1),2)));
				angle = Math.toDegrees(Math.atan2(y1-y2, x1-x2)) + 90;
				
				//make the angle not negative
				if (angle < 0) {
					angle += 360;
				}
				
				//turn the angle into a direction
				tempList2 = new ArrayList<String>();
				tempList2.add(distance.toString());
				if (angle >= 337.5 || angle < 22.5) {
					tempList2.add("North");
				}
				else if (angle >= 22.5 && angle < 67.5) {
					tempList2.add("NorthEast");
				}
				else if (angle >= 67.5 && angle < 112.5) {
					tempList2.add("East");
				}
				else if (angle >= 112.5 && angle < 157.5) {
					tempList2.add("SouthEast");
				}
				else if (angle >= 157.5 && angle < 202.5) {
					tempList2.add("South");
				}
				else if (angle >= 202.5 && angle < 247.5) {
					tempList2.add("SouthWest");
				}
				else if (angle >= 247.5 && angle < 292.5) {
					tempList2.add("West");
				}
				else if (angle >= 292.5 && angle < 337.5) {
					tempList2.add("NorthWest");
				}
				paths.put(tempList, tempList2);
			
			}
		}
	}
}
