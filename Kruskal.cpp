#include <stdio.h>
#include <stdlib.h>
#define V 9

struct Edge {
	int src;
	int dest;
	int weight;
};

struct DisjointSet {
	int parent;
	int rank;
};

int find_ds(struct DisjointSet sets[], int target) {
	if(sets[target].parent != target) {
		sets[target].parent = find_ds(sets, sets[target].parent);
	}
	return sets[target].parent;
}

void union_ds(struct DisjointSet sets[], int x, int y) {
	
	int rootX = find_ds(sets, x);
	int rootY = find_ds(sets, y);
	
	if(sets[rootX].rank < sets[rootY].rank) {
		sets[rootX].parent = y;
	}
	else if(sets[rootY].rank < sets[rootX].rank) {
		sets[rootY].parent = x;
	}
	else {
		sets[rootX].parent = y;
		sets[rootY].rank++;
	}
}

int compare(const void* a, const void* b) {
	Edge *edgeA = (Edge*) a;
	Edge *edgeB = (Edge*) b;
	
	return edgeA->weight - edgeB->weight;
}

void kruskal(Edge edges[], int totalEdges) {
	Edge result[V-1];
	DisjointSet sets[V];
	
	qsort(edges, totalEdges, sizeof(edges[0]), compare);
	
	for(int i = 0; i < V; i++) {
		sets[i].parent = i;
		sets[i].rank = 0;
	}
	
	int i = 0;
	int e = 0;
	
	while (i < totalEdges && e < V - 1) {
		Edge nextEdge = edges[i++];
		int x = find_ds(sets, nextEdge.src);
		int y = find_ds(sets, nextEdge.dest);
		
		if(x != y) {
			result[e++] = nextEdge;
			union_ds(sets, x, y);
		}
	}
	for(int i = 0; i < V-1; i++) {
		printf("%d - %d: %d\n", result[i].src, result[i].dest, result[i].weight);
	}
}

int main() {
	int edges[14][3] = {
		{0, 1, 4},
		{0, 7, 8},
		{1, 7, 11},
		{1, 2, 8},
		{7, 8, 7},
		{7, 6, 1},
		{6, 8, 6},
		{8, 2, 2},
		{2, 5, 4},
		{2, 3, 7},
		{3, 5, 14},
		{6, 5, 2},
		{5, 4, 10},
		{3, 4, 9}
	};
	struct Edge edges_res[14];
	for(int i = 0; i < 14; i++) {
		edges_res[i].src = edges[i][0];
		edges_res[i].dest = edges[i][1];
		edges_res[i].weight = edges[i][2];
	}
	kruskal(edges_res, 14);
}
