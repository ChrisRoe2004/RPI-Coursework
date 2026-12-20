package hw5;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.util.*;

import org.junit.jupiter.api.Test;

public class ProfessorPathsTest { 
	
	//testing if readData works
	@Test
	void readDataTest() {
		try {
			BufferedReader reader = new BufferedReader(new FileReader("data/courses.csv"));
			Map<String, Set<String>> testMap = new HashMap<>();
			Set<String> testSet = new HashSet<>();
			ProfessorParser.readData("data/courses.csv", testMap, testSet);
			reader.close();
		}
		catch (IOException e) {
			System.out.println(e);
		}
	}

	//testing the aspects of the small graph
	@Test
	void smallGraphTest() {
		try {
			
			//create the graph
			BufferedReader reader = new BufferedReader(new FileReader("data/small.csv"));
			ProfessorPaths pp = new ProfessorPaths();
			pp.createNewGraph("data/small.csv");
			
			//back and forth from p1 to p3
			assertEquals(pp.findPath("p1","p3"),"path from p1 to p3:\n"
					+ "p1 to p3 via C2\n");
			assertEquals(pp.findPath("p3","p1"),"path from p3 to p1:\n"
					+ "p3 to p1 via C2\n");
			
			//back and forth from p1 to p2
			assertEquals(pp.findPath("p1","p2"),"path from p1 to p2:\n"
					+ "p1 to p2 via C1\n");
			assertEquals(pp.findPath("p2","p1"),"path from p2 to p1:\n"
					+ "p2 to p1 via C1\n");
			
			//back and forth from p2 to p3
			assertEquals(pp.findPath("p2","p3"),"path from p2 to p3:\n"
					+ "p2 to p1 via C1\np1 to p3 via C2\n");
			assertEquals(pp.findPath("p3","p2"),"path from p3 to p2:\n"
					+ "p3 to p1 via C2\np1 to p2 via C1\n");
			
			//no path both ways
			assertEquals(pp.findPath("p1","p7"),"path from p1 to p7:\n"
					+ "no path found\n");
			assertEquals(pp.findPath("p7","p1"),"path from p7 to p1:\n"
					+ "no path found\n");
			
			//same existing
			assertEquals(pp.findPath("p1","p1"),"path from p1 to p1:\n");
			
			//first unknown
			assertEquals(pp.findPath("p4","p3"),"unknown professor p4\n");
			
			//second unknown
			assertEquals(pp.findPath("p3","p4"),"unknown professor p4\n");
			
			//both unknown
			assertEquals(pp.findPath("p0","p4"),"unknown professor p0\n"
					+ "unknown professor p4\n");
			
			//unknown to self
			assertEquals(pp.findPath("p4","p4"),"unknown professor p4\n");
			reader.close();
		}
		catch (IOException e) {
			System.out.println(e);
		}
	}
	
	//testing the aspects of the medium graph
	@Test
	void medGraphTest() {
		try {
			
			//create the graph
			BufferedReader reader = new BufferedReader(new FileReader("data/med.csv"));
			ProfessorPaths pp = new ProfessorPaths();
			pp.createNewGraph("data/med.csv");
			
			//back and forth from 48 to 6
			assertEquals(pp.findPath("48","6"),"path from 48 to 6:\n"
					+ "48 to 3 via ivory\n3 to 6 via salmon\n");
			assertEquals(pp.findPath("6","48"),"path from 6 to 48:\n"
					+ "6 to 3 via salmon\n3 to 48 via ivory\n");
			
			//back and forth from 18 to 39
			assertEquals(pp.findPath("18","39"),"path from 18 to 39:\n"
					+ "18 to 1 via purple\n1 to 39 via pink\n");
			assertEquals(pp.findPath("39","18"),"path from 39 to 18:\n"
					+ "39 to 1 via pink\n1 to 18 via purple\n");
	
			//back and forth from 48 to 705
			assertEquals(pp.findPath("48","705"),"path from 48 to 705:\n"
					+ "48 to 3 via ivory\n3 to 6 via salmon\n6 to 5 via red\n5 to 705 via olive\n");
			assertEquals(pp.findPath("705","48"),"path from 705 to 48:\n"
					+ "705 to 5 via olive\n5 to 6 via red\n6 to 3 via salmon\n3 to 48 via ivory\n");
			
			//no path both ways
			assertEquals(pp.findPath("359","22"),"path from 359 to 22:\n"
					+ "no path found\n");
			assertEquals(pp.findPath("22","359"),"path from 22 to 359:\n"
					+ "no path found\n");
	
			//same existing
			assertEquals(pp.findPath("511","511"),"path from 511 to 511:\n");
			
			//first unknown
			assertEquals(pp.findPath("2313123","511"),"unknown professor 2313123\n");
			
			//second unknown
			assertEquals(pp.findPath("48","2313123"),"unknown professor 2313123\n");
			
			//both unknown
			assertEquals(pp.findPath("2313123","67642"),"unknown professor 2313123\n"
					+ "unknown professor 67642\n");
			
			//unknown to self
			assertEquals(pp.findPath("67642","67642"),"unknown professor 67642\n");
			reader.close();
		}
		catch (IOException e) {
			System.out.println(e);
		}

	}
	
	//testing the aspects of the large graph
	@Test
	void largeGraphTest() {
		try {
			
			//create the graph
			BufferedReader reader = new BufferedReader(new FileReader("data/large.csv"));
			ProfessorPaths pp = new ProfessorPaths();
			pp.createNewGraph("data/large.csv");
			
			//back and forth from Meghan Fowler to Darlene Hoffman
			assertEquals(pp.findPath("Meghan Fowler","Darlene Hoffman"),"path from Meghan Fowler to Darlene Hoffman:\n"
					+ "Meghan Fowler to Kimberly Peterson via 71\nKimberly Peterson to Darlene Hoffman via 340\n");
			assertEquals(pp.findPath("Darlene Hoffman","Meghan Fowler"),"path from Darlene Hoffman to Meghan Fowler:\n"
					+ "Darlene Hoffman to Kimberly Peterson via 340\nKimberly Peterson to Meghan Fowler via 71\n");
			
			//back and forth from Deborah Oneill to Daniel Schultz
			assertEquals(pp.findPath("Deborah Oneill","Daniel Schultz"),"path from Deborah Oneill to Daniel Schultz:\n"
					+ "Deborah Oneill to Brett Phillips via 98\nBrett Phillips to Robert Williams via 45\nRobert Williams to Daniel Schultz via 116\n");
			assertEquals(pp.findPath("Daniel Schultz","Deborah Oneill"),"path from Daniel Schultz to Deborah Oneill:\n"
					+ "Daniel Schultz to Andrea Nguyen via 9\nAndrea Nguyen to Daniel Smith via 250\nDaniel Smith to Deborah Oneill via 98\n");
	
			//back and forth from Amanda Williams to Danielle Adams
			assertEquals(pp.findPath("Amanda Williams","Danielle Adams"),"path from Amanda Williams to Danielle Adams:\n"
					+ "Amanda Williams to Jessica Smith via 284\nJessica Smith to Tyrone Davis via 320\nTyrone Davis to Danielle Adams via 339\n");
			assertEquals(pp.findPath("Danielle Adams","Amanda Williams"),"path from Danielle Adams to Amanda Williams:\n"
					+ "Danielle Adams to David Floyd via 339\nDavid Floyd to Kelly Johnson via 151\nKelly Johnson to Amanda Williams via 284\n");
			
			//no path both ways
			//I honestly actually tried to find some that were not connected 
			//but after numerous inputs, couldnt
	
			//same existing
			assertEquals(pp.findPath("Morgan Smith","Morgan Smith"),"path from Morgan Smith to Morgan Smith:\n");
			
			//first unknown
			assertEquals(pp.findPath("Billy Bo Bob Junior","Morgan Smith"),"unknown professor Billy Bo Bob Junior\n");
			
			//second unknown
			assertEquals(pp.findPath("Danielle Adams","Billy Bo Bob Senior"),"unknown professor Billy Bo Bob Senior\n");
			
			//both unknown
			assertEquals(pp.findPath("Billy Bo Bob Junior","Billy Bo Bob Senior"),"unknown professor Billy Bo Bob Junior\n"
					+ "unknown professor Billy Bo Bob Senior\n");
			
			//unknown to self
			assertEquals(pp.findPath("Billy Bo Bob The Third","Billy Bo Bob The Third"),"unknown professor Billy Bo Bob The Third\n");
			reader.close();
		}
		catch (IOException e) {
			System.out.println(e);
		}

	}
	
	//testing loading multiple graphs with the same nodes
	//this caused some issues for me as my createNewGraph, in fact,
	//did not create a new graph at first
	@Test
	void loadMultipleGraphs() {
		try {
			
			//create the first graph, 
			//if the graph doesn't clear it will add a shortcut in the second
			BufferedReader reader = new BufferedReader(new FileReader("data/small2.csv"));
			ProfessorPaths pp = new ProfessorPaths();
			pp.createNewGraph("data/small2.csv");
			
			//test the base 
			assertEquals(pp.findPath("p3","p9"),"path from p3 to p9:\n"
					+ "p3 to p4 via C3\np4 to p9 via C4\n");
			assertEquals(pp.findPath("p9","p3"),"path from p9 to p3:\n"
					+ "p9 to p4 via C4\np4 to p3 via C3\n");
			reader.close();
			//create the second graph
			reader = new BufferedReader(new FileReader("data/small.csv"));
			pp.createNewGraph("data/small.csv");
			
			//should not tke the same path as before
			assertEquals(pp.findPath("p3","p9"),"path from p3 to p9:\n"
					+ "p3 to p1 via C2\np1 to p8 via C1\np8 to p9 via C3\n");
			assertEquals(pp.findPath("p9","p3"),"path from p9 to p3:\n"
					+ "p9 to p8 via C3\np8 to p1 via C1\np1 to p3 via C2\n");
			reader.close();
			
			
		}
		catch (IOException e) {
			System.out.println(e);
		}
		
		
	}
	
	
}
