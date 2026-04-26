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

#include <OpaqueBehavior.h>


UML::CommonBehavior::OpaqueBehavior::OpaqueBehavior(void)
{
}

const std::vector<std::string> & UML::CommonBehavior::OpaqueBehavior::getBody(void) const
{
	return _body;
}

void UML::CommonBehavior::OpaqueBehavior::addBody(const std::string & newBody)
{
	for (std::vector<std::string>::iterator i = _body.begin();
	  i != _body.end();
	  i++)
		if (*i == newBody)
			return;

	_body.push_back(newBody);
}

void UML::CommonBehavior::OpaqueBehavior::removeBody(const std::string & oldBody)
{
	for (std::vector<std::string>::iterator i = _body.begin();
	  i != _body.end();
	  i++)
		if (*i == oldBody)
		{
			_body.erase(i);
			return;
		}
}

void UML::CommonBehavior::OpaqueBehavior::clearBody(void)
{
	_body.clear();
}

const std::vector<std::string> & UML::CommonBehavior::OpaqueBehavior::getLanguage(void) const
{
	return _language;
}

void UML::CommonBehavior::OpaqueBehavior::addLanguage(const std::string & newLanguage)
{
	for (std::vector<std::string>::iterator i = _language.begin();
	  i != _language.end();
	  i++)
		if (*i == newLanguage)
			return;

	_language.push_back(newLanguage);
}

void UML::CommonBehavior::OpaqueBehavior::removeLanguage(const std::string & oldLanguage)
{
	for (std::vector<std::string>::iterator i = _language.begin();
	  i != _language.end();
	  i++)
		if (*i == oldLanguage)
		{
			_language.erase(i);
			return;
		}
}

void UML::CommonBehavior::OpaqueBehavior::clearLanguage(void)
{
	_language.clear();
}
