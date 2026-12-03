all:
	g++ -std=c++17 RedBlackTree.cpp RedBlackTreeTestsFirstStep.cpp -o tests
	g++ -std=c++17 RedBlackTree.cpp RemoveCheckpointTests.cpp -o checkpointtests
	g++ main.cpp RedBlackTree.cpp -o mytest
