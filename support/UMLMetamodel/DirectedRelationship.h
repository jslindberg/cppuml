///
/// @header UML::CommonStructure::DirectedRelationship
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
/// @class DirectedRelationship
///
/// @description
///
/// A DirectedRelationship represents a relationship between a collection of source model Elements and a collection of target model Elements.
///

#ifndef UML_COMMONSTRUCTURE_DIRECTEDRELATIONSHIP
#define UML_COMMONSTRUCTURE_DIRECTEDRELATIONSHIP

#include <Relationship.h>
#include <CommonStructureEnumerations.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>

namespace UML
{
	namespace CommonStructure
	{
		class Element;
	}
}

namespace UML
{
namespace CommonStructure
{

class DirectedRelationship :
  public virtual Relationship
{
protected:
	mutable std::vector<std::shared_ptr<UML::CommonStructure::Element>>	_source;
	///
	/// @var source
	/// @description
	/// Attribute source has the following properties:
	///   Subsets attribute UML::CommonStructure::Relationship::relatedElement
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// Specifies the source Element(s) of the DirectedRelationship.
	///

	mutable std::vector<std::shared_ptr<UML::CommonStructure::Element>>	_target;
	///
	/// @var target
	/// @description
	/// Attribute target has the following properties:
	///   Subsets attribute UML::CommonStructure::Relationship::relatedElement
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// Specifies the target Element(s) of the DirectedRelationship.
	///

public:
	DirectedRelationship(void);
	///
	/// @var source
	/// @description
	/// Attribute source has the following properties:
	///   Subsets attribute UML::CommonStructure::Relationship::relatedElement
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// Specifies the source Element(s) of the DirectedRelationship.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Element>> & 	getSource(void) const;

protected:
	virtual void	addSource(std::shared_ptr<UML::CommonStructure::Element> newSource);
	virtual void	removeSource(std::shared_ptr<UML::CommonStructure::Element> oldSource);
	virtual void	clearSource(void);
public:
	///
	/// @var target
	/// @description
	/// Attribute target has the following properties:
	///   Subsets attribute UML::CommonStructure::Relationship::relatedElement
	///   Derived
	///   Read Only
	///   Derived Union
	///
	/// Specifies the target Element(s) of the DirectedRelationship.
	///
	virtual const std::vector<std::shared_ptr<UML::CommonStructure::Element>> & 	getTarget(void) const;

protected:
	virtual void	addTarget(std::shared_ptr<UML::CommonStructure::Element> newTarget);
	virtual void	removeTarget(std::shared_ptr<UML::CommonStructure::Element> oldTarget);
	virtual void	clearTarget(void);
public:
};

} // CommonStructure
} // UML

#endif // UML_COMMONSTRUCTURE_DIRECTEDRELATIONSHIP
