package hw6;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.Test;



import java.io.*;



public class LegoPathsTest {

    // Test cases for the findPath method
//	 @Test
//	    void test0Test() {
//	    	try {
//	        	
//		    	//create the graph
//				BufferedReader reader = new BufferedReader(new FileReader("data/lego2010.csv"));
//				LegoPaths LP = new LegoPaths();
//				LP.createNewGraph("data/lego2010.csv");
//		    	
//				System.out.println(LP.findPath("3002 Black Brick 2 x 3","3002a Black Brick 2 x 3 without Cross Supports"));
//				reader.close();
//				
//	    	}
//	    	catch (IOException e) {
//				System.out.println(e);
//			}
//	    }
	
	
    @Test
    void test1960() {
    	
    	try {
    	
	    	//create the graph
			BufferedReader reader = new BufferedReader(new FileReader("data/lego1960.csv"));
			LegoPaths LP = new LegoPaths();
			LP.createNewGraph("data/lego1960.csv");
	    	
            // Two paths have the same minimum cost in this dataset.
            String a = "3008a White Brick 1 x 8 without Bottom Tubes, with Raised Cross Supports";
            String b = "3005 White Brick 1 x 1";
            String c = "453ac01 Red Window 1 x 4 x 2 Classic with Solid Studs [Complete]";
            String d = "604ac01 Red Window 1 x 6 x 3 Panorama (old type) with Solid Studs and Fixed Glass";
            String forward = LP.findPath(a, d);
            String header = "path from " + a + " to " + d + ":\n" + a + " to " + b + " with weight 0.045\n";
            String tail = "total cost: 1.045\n";
            assertTrue(forward.equals(header + b + " to " + c + " with weight 0.500\n"
                    + c + " to " + d + " with weight 0.500\n" + tail)
                    || forward.equals(header + b + " to " + d + " with weight 1.000\n" + tail), forward);

            String reverse = LP.findPath(d, a);
            String reverseHeader = "path from " + d + " to " + a + ":\n";
            String reverseTail = b + " to " + a + " with weight 0.045\n" + tail;
            assertTrue(reverse.equals(reverseHeader + d + " to " + c + " with weight 0.500\n"
                    + c + " to " + b + " with weight 0.500\n" + reverseTail)
                    || reverse.equals(reverseHeader + d + " to " + b + " with weight 1.000\n" + reverseTail), reverse);

			//no path
			assertEquals(LP.findPath("brickslot0003 Red Window Pane 1 x 2 x 3 for Slotted Bricks", "upn0475 Light Gray HO Scale VW Beetle, 1:38"),"path from brickslot0003 Red Window Pane 1 x 2 x 3 for Slotted Bricks to upn0475 Light Gray HO Scale VW Beetle, 1:38:\n"
					+ "no path found\n");
			assertEquals(LP.findPath("upn0475 Light Gray HO Scale VW Beetle, 1:38","brickslot0003 Red Window Pane 1 x 2 x 3 for Slotted Bricks"),"path from upn0475 Light Gray HO Scale VW Beetle, 1:38 to brickslot0003 Red Window Pane 1 x 2 x 3 for Slotted Bricks:\n"
					+ "no path found\n");
			
			//to self
			assertEquals(LP.findPath("upn0475 Light Gray HO Scale VW Beetle, 1:38","upn0475 Light Gray HO Scale VW Beetle, 1:38"),"path from upn0475 Light Gray HO Scale VW Beetle, 1:38 to upn0475 Light Gray HO Scale VW Beetle, 1:38:\n"
					+ "total cost: 0.000\n");
			
			//unknown one
			assertEquals(LP.findPath("a", "upn0475 Light Gray HO Scale VW Beetle, 1:38"),"unknown part a\n");
			assertEquals(LP.findPath("upn0475 Light Gray HO Scale VW Beetle, 1:38","a"),"unknown part a\n");
			
			//unknown both
			assertEquals(LP.findPath("a", "b"),"unknown part a\nunknown part b\n");
			assertEquals(LP.findPath("b", "a"),"unknown part b\nunknown part a\n");
			
			//to self unknown
			assertEquals(LP.findPath("a", "a"),"unknown part a\n");
			
			reader.close();
			
    	}
    	catch (IOException e) {
			System.out.println(e);
		}
    }
    
    @Test
    void test1970() {
    	try {
        	
	    	//create the graph
			BufferedReader reader = new BufferedReader(new FileReader("data/lego1970.csv"));
			LegoPaths LP = new LegoPaths();
			LP.createNewGraph("data/lego1970.csv");
	    	
			//normal path back and forth
			assertEquals(LP.findPath("604c01 Red Window 1 x 6 x 3 Panorama with Glass", "650 Milky White Hinge Coupling, Two Connected 2 x 2 Plates [Nylon]"),"path from 604c01 Red Window 1 x 6 x 3 Panorama with Glass to 650 Milky White Hinge Coupling, Two Connected 2 x 2 Plates [Nylon]:\n"
					+ "604c01 Red Window 1 x 6 x 3 Panorama with Glass to 32bc01 Red Door 1 x 2 x 3 Left with Hollow Studs, Fixed Glass with weight 0.048\n"
					+ "32bc01 Red Door 1 x 2 x 3 Left with Hollow Studs, Fixed Glass to 650 Milky White Hinge Coupling, Two Connected 2 x 2 Plates [Nylon] with weight 0.100\n"
					+ "total cost: 0.148\n");
			assertEquals(LP.findPath("650 Milky White Hinge Coupling, Two Connected 2 x 2 Plates [Nylon]","604c01 Red Window 1 x 6 x 3 Panorama with Glass"),"path from 650 Milky White Hinge Coupling, Two Connected 2 x 2 Plates [Nylon] to 604c01 Red Window 1 x 6 x 3 Panorama with Glass:\n"
					+ "650 Milky White Hinge Coupling, Two Connected 2 x 2 Plates [Nylon] to 32bc01 Red Door 1 x 2 x 3 Left with Hollow Studs, Fixed Glass with weight 0.100\n"
					+ "32bc01 Red Door 1 x 2 x 3 Left with Hollow Studs, Fixed Glass to 604c01 Red Window 1 x 6 x 3 Panorama with Glass with weight 0.048\n"
					+ "total cost: 0.148\n");
			
			//no path
			assertEquals(LP.findPath("647pr0001 White Road Sign Square with Parking Print","604c01 Red Window 1 x 6 x 3 Panorama with Glass"),"path from 647pr0001 White Road Sign Square with Parking Print to 604c01 Red Window 1 x 6 x 3 Panorama with Glass:\n"
					+ "no path found\n");
			assertEquals(LP.findPath("604c01 Red Window 1 x 6 x 3 Panorama with Glass","647pr0001 White Road Sign Square with Parking Print"),"path from 604c01 Red Window 1 x 6 x 3 Panorama with Glass to 647pr0001 White Road Sign Square with Parking Print:\n"
					+ "no path found\n");
			
			//to self
			assertEquals(LP.findPath("604c01 Red Window 1 x 6 x 3 Panorama with Glass","604c01 Red Window 1 x 6 x 3 Panorama with Glass"),"path from 604c01 Red Window 1 x 6 x 3 Panorama with Glass to 604c01 Red Window 1 x 6 x 3 Panorama with Glass:\n"
					+ "total cost: 0.000\n");
			
			//unknown one
			assertEquals(LP.findPath("a", "604c01 Red Window 1 x 6 x 3 Panorama with Glass"),"unknown part a\n");
			assertEquals(LP.findPath("604c01 Red Window 1 x 6 x 3 Panorama with Glass","a"),"unknown part a\n");
			
			//unknown both
			assertEquals(LP.findPath("a", "b"),"unknown part a\nunknown part b\n");
			assertEquals(LP.findPath("b", "a"),"unknown part b\nunknown part a\n");
			
			//to self unknown
			assertEquals(LP.findPath("a", "a"),"unknown part a\n");
			reader.close();
    	}
    	catch (IOException e) {
			System.out.println(e);
		}
    }
    
    @Test
    void test1980() {
    	try {
        	
	    	//create the graph
			BufferedReader reader = new BufferedReader(new FileReader("data/lego1980.csv"));
			LegoPaths LP = new LegoPaths();
			LP.createNewGraph("data/lego1980.csv");
	    	
			//normal path back and forth
			assertEquals(LP.findPath("003402 [No Color/Any Color] Sticker Sheet for Sets 310-3, 311-1, 312-3","3062a Yellow Brick Round 1 x 1 Solid Stud"),"path from 003402 [No Color/Any Color] Sticker Sheet for Sets 310-3, 311-1, 312-3 to 3062a Yellow Brick Round 1 x 1 Solid Stud:\n"
					+ "003402 [No Color/Any Color] Sticker Sheet for Sets 310-3, 311-1, 312-3 to 3039 Black Slope 45° 2 x 2 with weight 0.333\n"
					+ "3039 Black Slope 45° 2 x 2 to 3004 Black Brick 1 x 2 with weight 0.016\n"
					+ "3004 Black Brick 1 x 2 to 3062a Yellow Brick Round 1 x 1 Solid Stud with weight 0.026\n"
					+ "total cost: 0.376\n");
			assertEquals(LP.findPath("3062a Yellow Brick Round 1 x 1 Solid Stud","003402 [No Color/Any Color] Sticker Sheet for Sets 310-3, 311-1, 312-3"),"path from 3062a Yellow Brick Round 1 x 1 Solid Stud to 003402 [No Color/Any Color] Sticker Sheet for Sets 310-3, 311-1, 312-3:\n"
					+ "3062a Yellow Brick Round 1 x 1 Solid Stud to 3004 Black Brick 1 x 2 with weight 0.026\n"
					+ "3004 Black Brick 1 x 2 to 3039 Black Slope 45° 2 x 2 with weight 0.016\n"
					+ "3039 Black Slope 45° 2 x 2 to 003402 [No Color/Any Color] Sticker Sheet for Sets 310-3, 311-1, 312-3 with weight 0.333\n"
					+ "total cost: 0.376\n");
			
			//no path
			assertEquals(LP.findPath("wood03 [No Color/Any Color] Storage Box, Wooden with Red Sliding Top", "3315 Black Hinge Plate 2 x 4 - Male (Digger Bucket Holder)"),"path from wood03 [No Color/Any Color] Storage Box, Wooden with Red Sliding Top to 3315 Black Hinge Plate 2 x 4 - Male (Digger Bucket Holder):\n"
					+ "no path found\n");
			assertEquals(LP.findPath("3315 Black Hinge Plate 2 x 4 - Male (Digger Bucket Holder)","wood03 [No Color/Any Color] Storage Box, Wooden with Red Sliding Top"),"path from 3315 Black Hinge Plate 2 x 4 - Male (Digger Bucket Holder) to wood03 [No Color/Any Color] Storage Box, Wooden with Red Sliding Top:\n"
					+ "no path found\n");
			
			//to self
			assertEquals(LP.findPath("003402 [No Color/Any Color] Sticker Sheet for Sets 310-3, 311-1, 312-3","003402 [No Color/Any Color] Sticker Sheet for Sets 310-3, 311-1, 312-3"),"path from 003402 [No Color/Any Color] Sticker Sheet for Sets 310-3, 311-1, 312-3 to 003402 [No Color/Any Color] Sticker Sheet for Sets 310-3, 311-1, 312-3:\n"
					+ "total cost: 0.000\n");
			
			//unknown one
			assertEquals(LP.findPath("a", "003402 [No Color/Any Color] Sticker Sheet for Sets 310-3, 311-1, 312-3"),"unknown part a\n");
			assertEquals(LP.findPath("003402 [No Color/Any Color] Sticker Sheet for Sets 310-3, 311-1, 312-3","a"),"unknown part a\n");
			
			//unknown both
			assertEquals(LP.findPath("a", "b"),"unknown part a\nunknown part b\n");
			assertEquals(LP.findPath("b", "a"),"unknown part b\nunknown part a\n");
			
			//to self unknown
			assertEquals(LP.findPath("a", "a"),"unknown part a\n");
			reader.close();
    	}
    	catch (IOException e) {
			System.out.println(e);
		}
    }
    
   
    

    
    
	
}