package hw4;

import java.util.Iterator;
import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.Test;

public class GraphWrapperTest {
	@Test
    void testAddNode() {
        GraphWrapper graph = new GraphWrapper();
        graph.addNode("a");
        graph.addNode("b");
        graph.addNode("c");
        assertTrue(graph.listNodes().hasNext());
    }

    @Test
    void testAddEdge() {
        GraphWrapper graph = new GraphWrapper();
        graph.addNode("a");
        graph.addNode("b");
        graph.addEdge("a", "b", "4");
        assertTrue(graph.listChildren("a").hasNext());
    }

    @Test
    void testListNodes() {
        GraphWrapper graph = new GraphWrapper();
        graph.addNode("a");
        graph.addNode("b");
        graph.addNode("c");
        Iterator<String> nodeIterator = graph.listNodes();
        assertNotNull(nodeIterator);
    }

    @Test
    void testListChildren() {
        GraphWrapper graph = new GraphWrapper();
        graph.addNode("a");
        graph.addNode("b");
        graph.addEdge("a", "b", "4");
        Iterator<String> childrenIterator = graph.listChildren("a");
        assertTrue(childrenIterator.hasNext());
    }

    @Test
    void testMultipleEdges() {
        GraphWrapper graph = new GraphWrapper();
        graph.addNode("a");
        graph.addNode("b");
        graph.addEdge("a", "b", "4");
        graph.addEdge("a", "b", "5");
        graph.addEdge("a", "b", "6");
        Iterator<String> childrenIterator = graph.listChildren("a");
        assertEquals(3, countIterator(childrenIterator));
    }

    @Test
    void testDuplicateEdges() {
        GraphWrapper graph = new GraphWrapper();
        graph.addNode("a");
        graph.addNode("b");
        graph.addEdge("a", "b", "4");
        graph.addEdge("a", "b", "4");
        Iterator<String> childrenIterator = graph.listChildren("a");
        assertEquals(1, countIterator(childrenIterator));
    }

    @Test
    void testEdgeWithNonexistentNodes() {
        GraphWrapper graph = new GraphWrapper();
        graph.addNode("a");
        graph.addEdge("a", "b", "4");
        assertFalse(graph.listChildren("a").hasNext());
    }

    private int countIterator(Iterator<?> iterator) {
        int count = 0;
        while (iterator.hasNext()) {
            iterator.next();
            count++;
        }
        return count;
    }
    
    @Test
    void testAddNodeWithDuplicateNames() {
        GraphWrapper graph = new GraphWrapper();
        graph.addNode("a");
        graph.addNode("a");
        Iterator<String> nodeIterator = graph.listNodes();
        assertEquals(1, countIterator(nodeIterator));
    }

    @Test
    void testAddEdgeBetweenNonexistentNodes() {
        GraphWrapper graph = new GraphWrapper();
        graph.addNode("a");
        graph.addEdge("a", "b", "4");
        assertFalse(graph.listChildren("a").hasNext());
    }

    @Test
    void testListChildrenOfNodeWithNoEdges() {
        GraphWrapper graph = new GraphWrapper();
        graph.addNode("a");
        assertFalse(graph.listChildren("a").hasNext());
    }

    @Test
    void testListNodesWhenGraphIsEmpty() {
        GraphWrapper graph = new GraphWrapper();
        assertFalse(graph.listNodes().hasNext());
    }

    @Test
    void testSpecialCharactersInNodeNamesAndEdgeLabels() {
        GraphWrapper graph = new GraphWrapper();
        graph.addNode("node_1");
        graph.addNode("node_2");
        graph.addEdge("node_1", "node_2", "@$%&");
        Iterator<String> childrenIterator = graph.listChildren("node_1");
        assertTrue(childrenIterator.hasNext());
        assertEquals("node_2(@$%&)", childrenIterator.next());
    }

    @Test
    void testLargeNumberOfNodesAndEdges() {
        GraphWrapper graph = new GraphWrapper();
        int numberOfNodes = 1000;
        int numberOfEdges = 500;
        for (int i = 0; i < numberOfNodes; i++) {
            graph.addNode("node_" + i);
        }
        for (int i = 0; i < numberOfEdges; i++) {
            graph.addEdge("node_" + i, "node_" + (i + 1), String.valueOf(i));
        }
        Iterator<String> nodeIterator = graph.listNodes();
        assertEquals(numberOfNodes, countIterator(nodeIterator));
    }

    @Test
    void testEmptyStringsInNodesAndEdges() {
        GraphWrapper graph = new GraphWrapper();
        graph.addNode("");
        graph.addEdge("", "", "");
        Iterator<String> nodeIterator = graph.listNodes();
        assertTrue(nodeIterator.hasNext());
    }

    @Test
    void testVeryLongStrings() {
        GraphWrapper graph = new GraphWrapper();
        String longString = new String(new char[1000000]).replace('\0', 'x');
        graph.addNode(longString);
        graph.addEdge(longString, longString, longString);
        Iterator<String> nodeIterator = graph.listNodes();
        assertTrue(nodeIterator.hasNext());
    }


}
