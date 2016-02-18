-- MySQL dump 10.16  Distrib 10.1.11-MariaDB, for Linux (x86_64)
--
-- Host: localhost    Database: aocdb
-- ------------------------------------------------------
-- Server version	5.6.28-log

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Table structure for table `Account`
--

DROP TABLE IF EXISTS `Account`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `Account` (
  `AccountId` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `Username` varchar(20) NOT NULL,
  `Password` binary(120) NOT NULL,
  `RegistrationEmail` varchar(255) NOT NULL,
  `CurrentEmail` varchar(255) NOT NULL,
  `Ip` varbinary(16) NOT NULL,
  `CreationTime` int(10) unsigned NOT NULL,
  `ClientOnline` tinyint(1) unsigned NOT NULL,
  PRIMARY KEY (`AccountId`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `Account`
--

LOCK TABLES `Account` WRITE;
/*!40000 ALTER TABLE `Account` DISABLE KEYS */;
/*!40000 ALTER TABLE `Account` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `BuffPrototype`
--

DROP TABLE IF EXISTS `BuffPrototype`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `BuffPrototype` (
  `BuffPrototypeId` int(10) unsigned NOT NULL AUTO_INCREMENT,
  PRIMARY KEY (`BuffPrototypeId`),
  CONSTRAINT `BuffPrototype_ibfk_1` FOREIGN KEY (`BuffPrototypeId`) REFERENCES `SpellBuff` (`BuffId`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `BuffPrototype`
--

LOCK TABLES `BuffPrototype` WRITE;
/*!40000 ALTER TABLE `BuffPrototype` DISABLE KEYS */;
/*!40000 ALTER TABLE `BuffPrototype` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `Character`
--

DROP TABLE IF EXISTS `Character`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `Character` (
  `CharacterId` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `AlginId` tinyint(3) unsigned NOT NULL,
  PRIMARY KEY (`CharacterId`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `Character`
--

LOCK TABLES `Character` WRITE;
/*!40000 ALTER TABLE `Character` DISABLE KEYS */;
/*!40000 ALTER TABLE `Character` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `NewsBrief`
--

DROP TABLE IF EXISTS `NewsBrief`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `NewsBrief` (
  `NewsId` smallint(5) unsigned NOT NULL AUTO_INCREMENT,
  `Title` varchar(125) NOT NULL,
  `Description` varchar(255) NOT NULL,
  `CreationTime` int(10) unsigned NOT NULL,
  `Language` char(2) NOT NULL,
  `Active` tinyint(1) unsigned NOT NULL,
  PRIMARY KEY (`NewsId`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `NewsBrief`
--

LOCK TABLES `NewsBrief` WRITE;
/*!40000 ALTER TABLE `NewsBrief` DISABLE KEYS */;
/*!40000 ALTER TABLE `NewsBrief` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `NewsFull`
--

DROP TABLE IF EXISTS `NewsFull`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `NewsFull` (
  `NewsId` smallint(5) unsigned NOT NULL AUTO_INCREMENT,
  `Body` mediumtext NOT NULL,
  PRIMARY KEY (`NewsId`),
  CONSTRAINT `NewsFull_ibfk_1` FOREIGN KEY (`NewsId`) REFERENCES `NewsBrief` (`NewsId`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `NewsFull`
--

LOCK TABLES `NewsFull` WRITE;
/*!40000 ALTER TABLE `NewsFull` DISABLE KEYS */;
/*!40000 ALTER TABLE `NewsFull` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `Npc`
--

DROP TABLE IF EXISTS `Npc`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `Npc` (
  `NpcId` int(10) unsigned NOT NULL AUTO_INCREMENT,
  PRIMARY KEY (`NpcId`),
  CONSTRAINT `Npc_ibfk_1` FOREIGN KEY (`NpcId`) REFERENCES `Character` (`CharacterId`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `Npc`
--

LOCK TABLES `Npc` WRITE;
/*!40000 ALTER TABLE `Npc` DISABLE KEYS */;
/*!40000 ALTER TABLE `Npc` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `ObjectInstance`
--

DROP TABLE IF EXISTS `ObjectInstance`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `ObjectInstance` (
  `ObjectInstanceId` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `ObjectPrototypeId` int(10) unsigned NOT NULL,
  `Amount` int(10) unsigned NOT NULL,
  PRIMARY KEY (`ObjectInstanceId`),
  KEY `ObjectPrototypeId` (`ObjectPrototypeId`),
  CONSTRAINT `ObjectInstance_ibfk_1` FOREIGN KEY (`ObjectPrototypeId`) REFERENCES `ObjectPrototype` (`ObjectPrototypeId`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `ObjectInstance`
--

LOCK TABLES `ObjectInstance` WRITE;
/*!40000 ALTER TABLE `ObjectInstance` DISABLE KEYS */;
/*!40000 ALTER TABLE `ObjectInstance` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `ObjectPrototype`
--

DROP TABLE IF EXISTS `ObjectPrototype`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `ObjectPrototype` (
  `ObjectPrototypeId` int(10) unsigned NOT NULL,
  `Type` smallint(5) unsigned NOT NULL,
  PRIMARY KEY (`ObjectPrototypeId`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `ObjectPrototype`
--

LOCK TABLES `ObjectPrototype` WRITE;
/*!40000 ALTER TABLE `ObjectPrototype` DISABLE KEYS */;
/*!40000 ALTER TABLE `ObjectPrototype` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `Player`
--

DROP TABLE IF EXISTS `Player`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `Player` (
  `PlayerId` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `AccountId` int(10) unsigned NOT NULL,
  `Name` varchar(12) NOT NULL,
  PRIMARY KEY (`PlayerId`),
  KEY `AccountId` (`AccountId`),
  CONSTRAINT `Player_ibfk_1` FOREIGN KEY (`AccountId`) REFERENCES `Account` (`AccountId`) ON DELETE CASCADE ON UPDATE CASCADE,
  CONSTRAINT `Player_ibfk_2` FOREIGN KEY (`PlayerId`) REFERENCES `Character` (`CharacterId`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `Player`
--

LOCK TABLES `Player` WRITE;
/*!40000 ALTER TABLE `Player` DISABLE KEYS */;
/*!40000 ALTER TABLE `Player` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `Spell`
--

DROP TABLE IF EXISTS `Spell`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `Spell` (
  `SpellId` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `Name` varchar(20) NOT NULL,
  `SpellWord` varchar(128) NOT NULL,
  `Description` varchar(128) NOT NULL,
  `Category` int(10) unsigned NOT NULL,
  `Type` int(10) unsigned NOT NULL,
  PRIMARY KEY (`SpellId`),
  KEY `Type` (`Type`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `Spell`
--

LOCK TABLES `Spell` WRITE;
/*!40000 ALTER TABLE `Spell` DISABLE KEYS */;
/*!40000 ALTER TABLE `Spell` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `SpellBuff`
--

DROP TABLE IF EXISTS `SpellBuff`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `SpellBuff` (
  `BuffId` int(10) unsigned NOT NULL,
  `SpellId` int(10) unsigned NOT NULL,
  PRIMARY KEY (`BuffId`),
  KEY `SpellId` (`SpellId`),
  CONSTRAINT `SpellBuff_ibfk_1` FOREIGN KEY (`SpellId`) REFERENCES `Spell` (`SpellId`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `SpellBuff`
--

LOCK TABLES `SpellBuff` WRITE;
/*!40000 ALTER TABLE `SpellBuff` DISABLE KEYS */;
/*!40000 ALTER TABLE `SpellBuff` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `SpellType`
--

DROP TABLE IF EXISTS `SpellType`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `SpellType` (
  `SpellId` int(10) unsigned NOT NULL,
  `Type` int(10) unsigned NOT NULL,
  PRIMARY KEY (`SpellId`),
  KEY `Type` (`Type`),
  CONSTRAINT `SpellType_ibfk_1` FOREIGN KEY (`SpellId`) REFERENCES `Spell` (`SpellId`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `SpellType`
--

LOCK TABLES `SpellType` WRITE;
/*!40000 ALTER TABLE `SpellType` DISABLE KEYS */;
/*!40000 ALTER TABLE `SpellType` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `SpellTypePrototype`
--

DROP TABLE IF EXISTS `SpellTypePrototype`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `SpellTypePrototype` (
  `SpellTypeId` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `Name` varchar(128) NOT NULL,
  PRIMARY KEY (`SpellTypeId`),
  CONSTRAINT `SpellTypePrototype_ibfk_1` FOREIGN KEY (`SpellTypeId`) REFERENCES `SpellType` (`Type`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `SpellTypePrototype`
--

LOCK TABLES `SpellTypePrototype` WRITE;
/*!40000 ALTER TABLE `SpellTypePrototype` DISABLE KEYS */;
/*!40000 ALTER TABLE `SpellTypePrototype` ENABLE KEYS */;
UNLOCK TABLES;
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- Dump completed on 2016-02-16 19:18:43
