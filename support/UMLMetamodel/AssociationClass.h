///
/// @header UML::StructuredClassifiers::AssociationClass
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// cppuml is free software: you can redistribute it and/or modify it under the
/// terms of the GNU Lesser General Public License as published by the Free
/// Software Foundation, either version 3 of the License, or (at your option)
/// any later version.
///
/// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
/// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
/// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
/// details.
///
/// You should have received a copy of the GNU Lesser General Public License
/// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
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
