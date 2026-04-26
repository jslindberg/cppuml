///
/// @header UML::CommonBehavior::OpaqueBehavior
///
/// @author Jon Lindberg
/// @updated 2023-7-9.
/// @copyright 2023 Jon Lindberg.  All rights reserved.
///
/// @class OpaqueBehavior
///
/// @description
///
/// An OpaqueBehavior is a Behavior whose specification is given in a textual language other than UML.
///

#ifndef UML_COMMONBEHAVIOR_OPAQUEBEHAVIOR
#define UML_COMMONBEHAVIOR_OPAQUEBEHAVIOR

#include <Behavior.h>
#include <vector>
#include <set>
#include <array>
#include <memory>
#include <string>


namespace UML
{
namespace CommonBehavior
{

class OpaqueBehavior :
  public virtual Behavior
{
protected:
	std::vector<std::string>	_body;
	///
	/// @var body
	/// @description
	/// Attribute body has the following properties:
	///   Ordered
	///
	/// Specifies the behavior in one or more languages.
	///

	std::vector<std::string>	_language;
	///
	/// @var language
	/// @description
	/// Attribute language has the following properties:
	///   Ordered
	///
	/// Languages the body strings use in the same order as the body strings.
	///

public:
	OpaqueBehavior(void);
	///
	/// @var body
	/// @description
	/// Attribute body has the following properties:
	///   Ordered
	///
	/// Specifies the behavior in one or more languages.
	///
	virtual const std::vector<std::string> & 	getBody(void) const;

	virtual void	addBody(const std::string & newBody);
	virtual void	removeBody(const std::string & oldBody);
	virtual void	clearBody(void);

	///
	/// @var language
	/// @description
	/// Attribute language has the following properties:
	///   Ordered
	///
	/// Languages the body strings use in the same order as the body strings.
	///
	virtual const std::vector<std::string> & 	getLanguage(void) const;

	virtual void	addLanguage(const std::string & newLanguage);
	virtual void	removeLanguage(const std::string & oldLanguage);
	virtual void	clearLanguage(void);

};

} // CommonBehavior
} // UML

#endif // UML_COMMONBEHAVIOR_OPAQUEBEHAVIOR