package hw4;

import java.util.*;

public class Edge<N,E> {
	
	//variables
	private final N childNode;
	private final E edge;
	
	/**
	@param childNode	an N type that is the destination node
	@param edge			an E type that is the weight of the edge
	@requires childNode != null and be an N type
	@requires edge != null and be an E type
	@effects constructs a new Edge
	**/
	public Edge (N childNode,E edge) {
		this.edge = Objects.requireNonNull(edge);
		this.childNode = Objects.requireNonNull(childNode);
		
	}
	
	/**
	@requires childNode != null and be an N type
	@effects grabs and returns childNode
	@return childNode
	**/
	public N getNode() {
		return childNode;
		
	}
	
	/**
	@requires edge != null and be an E type
	@effects grabs and returns edge
	@return edge
	**/
	public E getEdgeLabel() {
		return edge;
	}
	
	/**
	@param o	an Object
	@requires o != null
	@requires childNode != null and be of type N
	@requires edge != null and be of type E
	@effects uses o as an Edge and compares the equality
	**/
	@Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        Edge<?, ?> other = (Edge<?, ?>) o;
        return Objects.equals(childNode, other.childNode) &&
               Objects.equals(edge, other.edge);
    }

    @Override
    public int hashCode() {
        return Objects.hash(childNode, edge);
    }
	
}
