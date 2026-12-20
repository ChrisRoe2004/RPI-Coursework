package hw6;

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;
import java.util.*;

public class LegoParser {

	public static void readData(String filename, Map<String, Set<String>> setPieces, Set<String> pieces, HashMap<ArrayList<String>, Double> weightMap)
			throws IOException {

		try (BufferedReader reader = new BufferedReader(new FileReader(filename))) {
			String line = null;
			
			ArrayList<String> map1 = new ArrayList<>();

			while ((line = reader.readLine()) != null) {
				boolean pieceAlreadyIn = false;
				int i = line.indexOf("\",\"");
				if ((i == -1) || (line.charAt(0) != '\"') || (line.charAt(line.length() - 1) != '\"')) {
					throw new IOException("File " + filename + " not a CSV (\"PART\",\"SET\") file.");
				}
				String piece = line.substring(1, i);
				String set = line.substring(i + 3, line.length() - 1);

				// Adds the piece to the set of all pieces. If piece is already in, add has
				// no effect.
				pieces.add(piece);

				// Adds the piece to the set for the given lego set
				Set<String> s = setPieces.get(set);
				
				if (s == null) {
					s = new HashSet<String>();
					setPieces.put(set, s);
				}
				else if (s.contains(piece)) {
					pieceAlreadyIn = true;
				}
				s.add(piece);
				
				
				//calculate weights early
				
				//if the set is of size
				if (s.size() >= 2) {
					
					//for every piece in the set
					for (String otherPiece : s) {
                        if (pieceAlreadyIn || otherPiece.equals(piece)) continue;
						
						//create a new map to store the pieces in
						map1 = new ArrayList<>();
						map1.add(piece);
						map1.add(otherPiece);
						
						//if the list is already in the map, 
						if (weightMap.containsKey(map1) && !pieceAlreadyIn) {
							
							//update the inverse weight of the piece
							double temp = weightMap.get(map1);
							temp += 1;
							weightMap.replace(map1, temp);
						}
						
						//else, add it to the map
						else if (!pieceAlreadyIn) {
							weightMap.put(map1, 1.0);
						}
						
						
						
						//do the same thing but swap the pieces
						map1 = new ArrayList<>();
						map1.add(otherPiece);
						map1.add(piece);
						
						if (weightMap.containsKey(map1) && !pieceAlreadyIn) {
							double temp = weightMap.get(map1);
							temp += 1;
							weightMap.replace(map1, temp);
						}
						else if (!pieceAlreadyIn) {
							weightMap.put(map1, 1.0);
						}
						
	
						
						
					}
					
					
				}
				
				
			}
	
		}
	}
	
}
