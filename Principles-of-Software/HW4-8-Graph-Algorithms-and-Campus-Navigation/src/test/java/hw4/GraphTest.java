package hw4;

import java.util.Iterator;
import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.Test;

public class GraphTest {

	@Test
    void allTest() {
        Graph<String, String> graph = new Graph<>();
        graph.addNode("a");
        graph.addNode("b");
        graph.addNode("c");
        assertEquals(graph.countNode(),3);
        graph.addEdge("a", "b", "4");
        graph.addEdge("a", "c", "3");
        graph.addEdge("c", "b", "7");
        assertEquals(graph.countEdge(),3);
        
    }
	
	@Test
    void allTestHard() {
        Graph<String, Integer> graph = new Graph<>();
        graph.addNode("a");
        graph.addNode("b");
        graph.addNode("c");
        assertEquals(graph.countNode(), 3);
        graph.addEdge("a", "c", 3);
        graph.addEdge("a", "b", 4);
        graph.addEdge("c", "b", 7);
        graph.addEdge("c", "b", 1);
        graph.addEdge("c", "b", 3);
        graph.addEdge("c", "b", 7);
        graph.addEdge("c", "d", 7);
        assertEquals(graph.countEdge(), 5);
        assertEquals(graph.countNode(), 3);

        // Test listChildren for node "a"
        Iterator<String> childrenIterator = graph.listChildren("a");
        assertTrue(childrenIterator.hasNext());
        assertEquals(childrenIterator.next(), "b(4)");
        assertTrue(childrenIterator.hasNext());
        assertEquals(childrenIterator.next(), "c(3)");
        assertFalse(childrenIterator.hasNext()); // No more elements expected
    }
	
}
