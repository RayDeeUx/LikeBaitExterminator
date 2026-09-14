#include <Geode/modify/CommentCell.hpp>
#include <Geode/modify/DailyLevelNode.hpp>
#include <Geode/modify/InfoLayer.hpp>
#include <ctre.hpp>

using namespace geode::prelude;

int dailyLevelID = -1;
int currentLevelID = -1;

static bool isLikebait(const std::string_view comment) {
	return ctre::match<"(?i:(?i:[\\S ]+)?(?i:here.before|i.?.(?i:[\\S ]+)?hack(?i:ed)?.(?i:this.?comment|my)|(?i:(?i:\\d?.?)?li?(?i:ek|ke)(?i:s|d)?\\W?\\W?(?i:\\d|if|si|,|=|button|this.(?i:comment|if)|for|to))|(?i:can.i|if.this).?(?i:[gh]ets?.)?(?i:\\d|top)|claim.?your(?i:[\\S ]+)?ticket|this.comment.is(?i:.not)?.hack(?i:ed)?|(?i:enough|every.\\d+(?i:[\\S ]+)?).li?(?i:ek|ke)s?|(?i:pl[sz]|get).(?i:[\\S ]+)?\\d+.li?(?i:ek|ke)s?|this.comment.+li?(?i:ek|ke)s?|li?(?i:ek|ke)s?(?i:[\\S]+)?.(?i:or|and).i?|for.(?i:[\\S ]+).li?(?i:ek|ke)s?|pl[sz].li?(?i:ek|ke)s?|i.li?(?i:ek|ke)s?.li?(?i:ek|ke)s?.?s|if.u.li?(?i:ek|ke)s?)(?i:[\\S ]+)?|^li?(?i:ek|ke)s?.(?i:this.)(?i:[\\S ]+)?|^(?=if.(?i:yo)?u.li?(?i:ek|ke)s?.this.then.you(?i:.?re?|(?i:[\\S ]+)?(?i:money|dollars|get|\\$))|i.want.(?i:yo)?u(?i:[\\S ]+)?li?(?i:ek|ke)s?.this)|(?i:this.is(?i:.an?)?)?.(?i:un)?hacked.comment|(?i:pl(?i:s|z|ease?).)?li?(?i:ek|ke)s?(?i:.this)?(?i:.comment)?.so|gi(?i:v|m+i?)e.m(?i:ai|y).li?(?i:ek|ke)s?|li?(?i:ek|ke).my.comment|pass:?.\\d+.li?(?i:ek|ke)s?.?(?i:pl(?i:s|z|ease?)?|so)|(?i:[\\S ]+)?comentario(?i:[\\S ]+)?hackeado(?i:[\\S ]+)?li?(?i:ek|ke)s?(?i:.infini?tos)?|if.this.gets.li?(?i:ek|ke)s?|(?i:\\d+).li?(?i:ek|ke)s?|unhacked.com+ent|pass.is.\\d+.(?i:li?(?i:ek|ke)s?|(?i:pl(?i:s|z|ease?)?|so))|(?i:[\\S ]*)?(?i:top[\\S ]*comment|before.?rate(?i:.ticket)?))(?i:[\\S ]+)?(?i:(?!level|and|&).)*$", ctre::case_insensitive>(comment);
}

class $modify(CommentCell) {
	void loadFromComment(GJComment* p0) {
		if ((dailyLevelID != currentLevelID) && Mod::get()->getSettingValue<bool>("onlyOnDaily") && Mod::get()->getSettingValue<bool>("enabled")) {
			CommentCell::loadFromComment(p0);
			return;
		}
		const std::string& commentString = static_cast<std::string>(p0->m_commentString);
		if (Mod::get()->getSettingValue<bool>("enabled") && isLikebait(commentString) && p0->m_userID != 16) {
			if (Mod::get()->getSettingValue<bool>("markAsSpam")) p0->m_isSpam = true;
			this->setUserObject("originalComment"_spr, CCString::create(p0->m_commentString));
			p0->m_commentString = Mod::get()->getSettingValue<std::string>("replacementText");
		}
		CommentCell::loadFromComment(p0);
		if (Mod::get()->getSettingValue<bool>("enabled") && Mod::get()->getSettingValue<bool>("hideShowButton") && p0->m_isSpam) {
			if (auto spamButton = this->getChildByIDRecursive("spam-button")) {
				spamButton->setVisible(false);
			}
		}
	}
};

class $modify(DailyLevelNode) {
	bool init(GJGameLevel* p0, DailyLevelPage* p1, bool p2) {
		if (!DailyLevelNode::init(p0, p1, p2)) return false;
		if (!p0) return true;
		dailyLevelID = p0->m_levelID.value();
		return true;
	}
};

class $modify(InfoLayer) {
	bool init(GJGameLevel* level, GJUserScore* score, GJLevelList* list) {
		if (!InfoLayer::init(level, score, list)) return false;
		if (!level) return true;
		currentLevelID = level->m_levelID.value();
		return true;
	}
};
