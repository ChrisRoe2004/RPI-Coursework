package hw8;

import javafx.application.Application;
import javafx.application.Platform;
import javafx.geometry.Bounds;
import javafx.geometry.Insets;
import javafx.scene.Scene;
import javafx.scene.control.Alert;
import javafx.scene.control.Button;
import javafx.scene.control.Label;
import javafx.scene.control.ScrollPane;
import javafx.scene.image.Image;
import javafx.scene.image.ImageView;
import javafx.scene.input.MouseButton;
import javafx.scene.input.MouseEvent;
import javafx.scene.layout.BorderPane;
import javafx.scene.layout.HBox;
import javafx.scene.layout.Pane;
import javafx.scene.paint.Color;
import javafx.scene.shape.Circle;
import javafx.scene.shape.Line;
import javafx.stage.Stage;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Locale;

import hw6.LegoPaths.Route;
import hw7.CampusFunctions;
import hw7.CampusPaths;

public class RPICampusPathsMain extends Application {

    private String building1;
    private String building2;
    private final HashSet<String> buildingSet = new HashSet<>();
    private final HashMap<String, ArrayList<String>> buildings = new HashMap<>();
    private final HashMap<ArrayList<String>, ArrayList<String>> paths = new HashMap<>();
    private final HashSet<String> IDs = new HashSet<>();

    private ImageView mapView;
    private Pane mapPane;
    private ScrollPane scrollPane;
    private Label status;
    private Route<String> route;
    private double scale = 1;
    private double zoom = 1;
    private double pressedX;
    private double pressedY;
    private boolean dragging;

    @Override
    public void start(Stage primaryStage) {
        Image mapImage;
        try {
            CampusPaths.createNewGraph(buildingSet, buildings, paths, IDs);
            mapImage = new Image(Path.of("data", "RPI_campus_map_2010_extra_nodes_edges.png").toUri().toString());
            if (mapImage.isError()) throw new IllegalStateException("Campus map image could not be loaded.");
        } catch (RuntimeException ex) {
            Alert alert = new Alert(Alert.AlertType.ERROR,
                    "Unable to load campus data. Run the application from the project directory.");
            alert.showAndWait();
            return;
        }

        BorderPane root = new BorderPane();
        mapView = new ImageView(mapImage);
        mapView.setPreserveRatio(true);
        mapView.setMouseTransparent(true);
        mapPane = new Pane(mapView);
        scrollPane = new ScrollPane(mapPane);
        scrollPane.setPannable(true);
        scrollPane.setHbarPolicy(ScrollPane.ScrollBarPolicy.ALWAYS);
        scrollPane.setVbarPolicy(ScrollPane.ScrollBarPolicy.ALWAYS);
        root.setCenter(scrollPane);

        Button zoomIn = new Button("Zoom +");
        Button zoomOut = new Button("Zoom -");
        Button reset = new Button("Reset");
        zoomIn.setOnAction(event -> changeZoom(1.25));
        zoomOut.setOnAction(event -> changeZoom(0.8));
        reset.setOnAction(event -> reset());
        HBox controls = new HBox(8, zoomIn, zoomOut, reset);
        controls.setPadding(new Insets(8));
        root.setTop(controls);

        status = new Label("Select a starting building on the map.");
        status.setWrapText(true);
        status.setPadding(new Insets(8));
        root.setBottom(status);

        mapPane.addEventFilter(MouseEvent.MOUSE_PRESSED, event -> {
            pressedX = event.getSceneX();
            pressedY = event.getSceneY();
            dragging = false;
        });
        mapPane.addEventFilter(MouseEvent.MOUSE_DRAGGED, event -> {
            if (Math.hypot(event.getSceneX() - pressedX, event.getSceneY() - pressedY) > 5) {
                dragging = true;
            }
        });
        mapPane.setOnMouseClicked(event -> {
            if (!dragging && event.getButton() == MouseButton.PRIMARY && event.isStillSincePress()) {
                handleMapClick(event.getX(), event.getY());
            }
        });

        scrollPane.viewportBoundsProperty().addListener((observable, before, after) -> {
            if (after.getWidth() > 0 && after.getHeight() > 0 &&
                    (Math.abs(before.getWidth() - after.getWidth()) > 1 ||
                     Math.abs(before.getHeight() - after.getHeight()) > 1)) {
                Platform.runLater(() -> {
                    if (route != null) fitRoute();
                    else updateMap();
                });
            }
        });

        primaryStage.setScene(new Scene(root, 900, 680));
        primaryStage.setTitle("RPI Campus Paths");
        primaryStage.show();
        Platform.runLater(this::reset);
    }

    // Convert the dataset's coordinates to the supplied campus map image coordinates.
    private static final double MAP_X_SCALE = 0.995644;
    private static final double MAP_Y_SCALE = 0.995913;
    private static final double MAP_X_OFFSET = -48.836;
    private static final double MAP_Y_OFFSET = -57.129;

    private double x(String id) {
        return Double.parseDouble(buildings.get(id).get(1)) * MAP_X_SCALE + MAP_X_OFFSET;
    }

    private double y(String id) {
        return Double.parseDouble(buildings.get(id).get(2)) * MAP_Y_SCALE + MAP_Y_OFFSET;
    }
    private String name(String id) { return buildings.get(id).get(0); }

    private double fitScale() {
        Bounds viewport = scrollPane.getViewportBounds();
        double width = Math.max(1, viewport.getWidth() - 2);
        double height = Math.max(1, viewport.getHeight() - 2);
        return Math.min(width / mapView.getImage().getWidth(), height / mapView.getImage().getHeight());
    }

    private void updateMap() {
        scale = Math.min(6.0, fitScale() * zoom);
        double width = mapView.getImage().getWidth() * scale;
        double height = mapView.getImage().getHeight() * scale;
        mapView.setFitWidth(width);
        mapView.setFitHeight(height);
        mapPane.setMinSize(width, height);
        mapPane.setPrefSize(width, height);
        mapPane.setMaxSize(width, height);
        mapPane.getChildren().setAll(mapView);

        // Draw the route using the same map coordinates as the building markers.
        if (route != null) {
            List<String> nodes = route.nodes();
            for (int i = 1; i < nodes.size(); i++) {
                String from = nodes.get(i-1);
                String to = nodes.get(i);
                Line line = new Line(x(from) * scale, y(from) * scale, x(to) * scale, y(to) * scale);
                line.setStroke(Color.DODGERBLUE);
                line.setStrokeWidth(4);
                line.setMouseTransparent(true);
                mapPane.getChildren().add(line);
            }
        }

        for (String id : buildings.keySet()) {
            if (!name(id).isEmpty()) {
                boolean selected = id.equals(building1) || id.equals(building2);
                Circle marker = new Circle(x(id) * scale, y(id) * scale, selected ? 7 : 3.5,
                        selected ? Color.RED : Color.DARKRED);
                marker.setOpacity(selected ? 0.95 : 0.65);
                marker.setStroke(Color.WHITE);
                marker.setStrokeWidth(0.8);
                marker.setMouseTransparent(true);
                mapPane.getChildren().add(marker);
            }
        }
    }

    private void handleMapClick(double screenX, double screenY) {
        if (screenX < 0 || screenY < 0 ||
                screenX > mapView.getFitWidth() || screenY > mapView.getFitHeight()) return;

        String closest = findClosestBuilding(screenX, screenY);
        if (closest == null) {
            status.setText("Select a building marker on the map.");
            return;
        }
        if (building1 == null || building2 != null) {
            building1 = closest;
            building2 = null;
            route = null;
            status.setText("Start: " + name(building1) + ". Select a destination.");
            updateMap();
        } else {
            building2 = closest;
            route = CampusFunctions.findRoute(buildings, paths, building1, building2);
            if (route == null) {
                status.setText("There is no path from " + name(building1) + " to " + name(building2) + ".");
                updateMap();
            } else {
                status.setText(String.format(Locale.US, "%s to %s | %.3f pixel units",
                        name(building1), name(building2), route.cost()));
                fitRoute();
            }
        }
    }

    private String findClosestBuilding(double screenX, double screenY) {
        String closest = null;
        double minDistance = 14;
        for (String id : buildings.keySet()) {
            if (name(id).isEmpty()) continue;
            double distance = Math.hypot(screenX - x(id) * scale, screenY - y(id) * scale);
            if (distance < minDistance) {
                minDistance = distance;
                closest = id;
            }
        }
        return closest;
    }

    private void fitRoute() {
        if (route == null) return;
        double minX = Double.POSITIVE_INFINITY;
        double minY = Double.POSITIVE_INFINITY;
        double maxX = Double.NEGATIVE_INFINITY;
        double maxY = Double.NEGATIVE_INFINITY;
        for (String id : route.nodes()) {
            minX = Math.min(minX, x(id));
            minY = Math.min(minY, y(id));
            maxX = Math.max(maxX, x(id));
            maxY = Math.max(maxY, y(id));
        }
        Bounds viewport = scrollPane.getViewportBounds();
        double targetScale = Math.min(Math.max(1, viewport.getWidth() - 80) / Math.max(50, maxX - minX),
                Math.max(1, viewport.getHeight() - 80) / Math.max(50, maxY - minY));
        zoom = Math.max(1, targetScale / fitScale());
        updateMap();
        centerOn((minX + maxX) / 2, (minY + maxY) / 2);
    }

    private void changeZoom(double multiplier) {
        Bounds viewport = scrollPane.getViewportBounds();
        double centerX = (scrollPane.getHvalue() * Math.max(0, mapView.getFitWidth() - viewport.getWidth())
                + Math.min(viewport.getWidth(), mapView.getFitWidth()) / 2) / scale;
        double centerY = (scrollPane.getVvalue() * Math.max(0, mapView.getFitHeight() - viewport.getHeight())
                + Math.min(viewport.getHeight(), mapView.getFitHeight()) / 2) / scale;
        zoom = Math.max(1, Math.min(6.0 / fitScale(), zoom * multiplier));
        updateMap();
        centerOn(centerX, centerY);
    }

    private void centerOn(double mapX, double mapY) {
        Platform.runLater(() -> {
            Bounds viewport = scrollPane.getViewportBounds();
            double horizontal = mapView.getFitWidth() - viewport.getWidth();
            double vertical = mapView.getFitHeight() - viewport.getHeight();
            scrollPane.setHvalue(horizontal <= 0 ? 0 :
                    Math.max(0, Math.min(1, (mapX * scale - viewport.getWidth() / 2) / horizontal)));
            scrollPane.setVvalue(vertical <= 0 ? 0 :
                    Math.max(0, Math.min(1, (mapY * scale - viewport.getHeight() / 2) / vertical)));
        });
    }

    private void reset() {
        building1 = null;
        building2 = null;
        route = null;
        zoom = 1;
        status.setText("Select a starting building on the map.");
        updateMap();
        scrollPane.setHvalue(0);
        scrollPane.setVvalue(0);
    }

    public static void main(String[] args) {
        launch(args);
    }
}
