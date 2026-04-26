///
/// @header UML::StructuredClassifiers::AssociationClass
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class AssociationClass
///
/// @description
///
/// A model element that has both Association and Class properties. An AssociationClass can be seen as an Association that also has Class properties, or as a Class that also has Association properties. It not only connects a set of Classifiers but also defines a set of Features that belong to the Association itself and not to any of the associated Classifiers.
///
/// Rule:  cannot_be_defined
/// Description:
///	An AssociationClass cannot be defined between itself and something else.
/// Body:
///	self.endType()->excludes(self) and self.endType()->collect(et|et.oclAsType(Classifier).allParents())->flatten()->excludes(self)
///
/// Rule:  disjoint_attributes_ends
/// Description:
///	The owned attributes and owned ends of an AssociationClass are disjoint.
/// Body:
///	ownedAttribute->intersection(ownedEnd)->isEmpty()
///

#ifndef UML_STRUCTUREDCLASSIFIERS_ASSOCIATIONCLASS
#define UML_STRUCTUREDCLASSIFIERS_ASSOCIATIONCLASS

#include <Class.h>
#include <Association.h>
#include <StructuredClassifiersEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace StructuredClassifiers
{

class AssociationClass :
  public virtual Class,
  public virtual Association
{
protected:
public:
	AssociationClass(void);
};

} // StructuredClassifiers
} // UML

#endif // UML_STRUCTUREDCLASSIFIERS_ASSOCIATIONCLASS