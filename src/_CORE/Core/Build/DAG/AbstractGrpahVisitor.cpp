/*
  
 Creator : Chirag Balakrishna
 Mail : chiragbalakrishna580@gmail.com
 Version : 0.1.2
 Date : 13-12-2026
 License : GPL V3
 
 */

#include <stddef.h>

template <typename T>
class Node;

template <typename T>
class AbstractGraphVisitor {
public:
  virtual ~AbstractGraphVisitor() = default;

  virtual void beginVisit() {}
  virtual void endVisit() {}
  virtual void visitEdge(Node<T>* lhs, Node<T>* rhs) {}
  virtual void visitNode(Node<T>* node) {}
};