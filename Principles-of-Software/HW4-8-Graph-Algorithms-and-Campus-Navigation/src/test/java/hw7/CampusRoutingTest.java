package hw7;

import hw4.Graph;
import hw6.LegoPaths;
import hw6.LegoPaths.Route;
import org.junit.jupiter.api.Test;
import java.util.*;
import static org.junit.jupiter.api.Assertions.*;

public class CampusRoutingTest {
    @Test
    void weightedGraphChoosesCheaperIndirectRoute() {
        Graph<String, Double> graph = new Graph<>();
        for (String node : List.of("a", "b", "c", "d")) graph.addNode(node);
        graph.addEdge("a", "b", 10.0);
        graph.addEdge("a", "c", 2.0);
        graph.addEdge("c", "b", 1.0);
        graph.addEdge("b", "c", 0.0);
        Route<String> route = LegoPaths.shortestPath(graph, "a", "b");
        assertEquals(List.of("a", "c", "b"), route.nodes());
        assertEquals(3.0, route.cost(), 1e-9);
        assertNull(LegoPaths.shortestPath(graph, "b", "d"));
        assertEquals(0.0, LegoPaths.shortestPath(graph, "a", "a").cost());
    }

    @Test
    void campusRoutesMatchIndependentAllPairsShortestDistances() {
        HashSet<String> buildingSet = new HashSet<>();
        HashSet<String> ids = new HashSet<>();
        HashMap<String, ArrayList<String>> buildings = new HashMap<>();
        HashMap<ArrayList<String>, ArrayList<String>> paths = new HashMap<>();
        CampusPaths.createNewGraph(buildingSet, buildings, paths, ids);
        assertEquals(buildings.keySet(), ids);

        List<String> nodes = new ArrayList<>(ids);
        Map<String, Integer> indexes = new HashMap<>();
        int size = nodes.size();
        double[][] distances = new double[size][size];
        for (int i = 0; i < size; i++) {
            indexes.put(nodes.get(i), i);
            Arrays.fill(distances[i], Double.POSITIVE_INFINITY);
            distances[i][i] = 0;
        }
        for (var edge : paths.entrySet()) {
            int from = indexes.get(edge.getKey().get(0));
            int to = indexes.get(edge.getKey().get(1));
            distances[from][to] = Double.parseDouble(edge.getValue().get(0));
        }
        for (int k = 0; k < size; k++)
            for (int i = 0; i < size; i++)
                for (int j = 0; j < size; j++)
                    distances[i][j] = Math.min(distances[i][j], distances[i][k] + distances[k][j]);

        List<String> named = nodes.stream().filter(id -> !buildings.get(id).get(0).isEmpty()).toList();
        for (String from : named) {
            for (String to : named) {
                Route<String> route = CampusFunctions.findRoute(buildings, paths, from, to);
                double expected = distances[indexes.get(from)][indexes.get(to)];
                if (Double.isInfinite(expected)) {
                    assertNull(route);
                } else {
                    assertNotNull(route);
                    assertEquals(from, route.nodes().getFirst());
                    assertEquals(to, route.nodes().getLast());
                    assertEquals(expected, route.cost(), 1e-8);
                    for (int i = 1; i < route.nodes().size(); i++) {
                        assertTrue(paths.containsKey(new ArrayList<>(List.of(route.nodes().get(i-1), route.nodes().get(i)))));
                    }
                }
            }
        }
    }
}
