.pragma library

// Activity kinds in groups, for the activity type list. Every kind in activityKindTranslations is in one group.
var activityKindGroups = [
    { "name": qsTr("Running"), "kinds": [
        "Running", "TrailRun", "Treadmill", "IndoorTrack", "CrossCountryRunning", "Orienteering", "ObstacleRace",
        "TrackAndField", "Athletics"
    ] },
    { "name": qsTr("Walking"), "kinds": [
        "Walking", "Hiking", "IndoorWalking", "Trekking", "MountainHike", "Mountaineering", "RaceWalking", "Snowshoe",
        "Stairs"
    ] },
    { "name": qsTr("Cycling"), "kinds": [
        "Cycling", "IndoorCycling", "Spinning", "EBike", "BikeCommute", "Bmx", "DynamicCycle", "Handcycling",
        "HandcyclingIndoor"
    ] },
    { "name": qsTr("Swimming"), "kinds": [
        "Swimming", "PoolSwim", "OpenSwimming", "Diving", "Snorkeling", "Finswimming", "ArtisticSwimming", "WaterPolo"
    ] },
    { "name": qsTr("Water sports"), "kinds": [
        "Rowing", "Kayaking", "Canoeing", "Paddling", "StandUpPaddleboarding", "Surfing", "Windsurfing", "Kitesurfing",
        "Sailing", "SailRace", "SailExpedition", "Grinding", "Wakeboarding", "Wakesurfing", "WaterSkiing", "Rafting",
        "DragonBoat", "WaterTubing", "Flowriding", "JetSkiing", "WaterScooter", "Powerboating", "Boating", "Marine",
        "OtherWaterSports"
    ] },
    { "name": qsTr("Gym"), "kinds": [
        "FreeTraining", "Hiit", "Crossfit", "FunctionalTraining", "CrossTraining", "CrossTrainer", "EllipticalTrainer",
        "RowingMachine", "StairStepper", "StairClimber", "Stepper", "AirWalker", "IndoorFitness", "FitnessEquipment",
        "JumpRope", "Trampoline", "HulaHoop", "PhysicalTraining", "FitnessExercises", "Cardio", "Training", "Cooldown",
        "Rolling"
    ] },
    { "name": qsTr("Strength"), "kinds": [
        "StrengthTraining", "CoreTraining", "Weightlifting", "Barbell", "Dumbbell", "Deadlift", "SmithMachine",
        "UpperBody", "LowerBody", "Abs", "Back", "PushUps", "PullUps", "SitUps", "Plank", "Burpee", "BattleRope",
        "WallBall", "HorizontalBar", "ParallelBars"
    ] },
    { "name": qsTr("Dance"), "kinds": [
        "Dance", "Aerobics", "AerobicExercise", "AerobicCombo", "StepAerobics", "Zumba", "CardioCombat", "BodyCombat",
        "Ballet", "BallroomDance", "BellyDance", "Breaking", "FolkDance", "HipHop", "JazzDance", "LatinDance",
        "ModernDance", "PoleDance", "SquareDance", "StreetDance", "PlazaDancing"
    ] },
    { "name": qsTr("Mind and body"), "kinds": [
        "Yoga", "Pilates", "Stretching", "Flexibility", "Breathwork", "Meditation", "TaiChi", "MindAndBody",
        "Gymnastics", "MassGymnastics"
    ] },
    { "name": qsTr("Martial arts"), "kinds": [
        "Boxing", "Kickboxing", "MartialArts", "MixedMartialArts", "Karate", "Judo", "Jujitsu", "Taekwondo", "TaeBo",
        "MuayThai", "Kendo", "Fencing", "Wrestling", "FreeSparring"
    ] },
    { "name": qsTr("Team sports"), "kinds": [
        "Soccer", "Futsal", "BeachSoccer", "Basketball", "Volleyball", "BeachVolleyball", "Handball",
        "AmericanFootball", "AustralianFootball", "Rugby", "Baseball", "Softball", "SoftballSlowPitch", "Cricket",
        "Hockey", "Lacrosse", "UltimateDisc", "Dodgeball", "Kabaddi", "SepakTakraw", "Gateball", "TeamSport"
    ] },
    { "name": qsTr("Racket sports"), "kinds": [
        "Tennis", "TableTennis", "Badmington", "Squash", "Padel", "Pickleball", "Racquetball", "PlatformTennis",
        "JaiAlai", "Shuttlecock", "Racket"
    ] },
    { "name": qsTr("Winter"), "kinds": [
        "Skiing", "CrossCountrySkiing", "XcClassicSki", "Snowboarding", "IceSkating", "IndoorIceSkating", "IceHockey",
        "Curling", "Biathlon", "Luge", "Bobsleigh", "Sledding", "Snowmobiling", "SnowSports", "WinterSport",
        "OtherWinterSports"
    ] },
    { "name": qsTr("Outdoor"), "kinds": [
        "RockClimbing", "ClimbIndoor", "Bouldering", "FloorClimbing", "InlineSkating", "RollerSkating",
        "Skateboarding", "Skating", "Parkour", "HorseRiding", "Equestrian", "Golf", "DiscGolf", "Frisbee",
        "DiscSports", "Archery", "Shooting", "Hunting", "Fishing", "KiteFlying", "Swing", "Tactical", "Jumpmaster"
    ] },
    { "name": qsTr("Air and motor"), "kinds": [
        "Flying", "HangGliding", "Paragliding", "SkyDiving", "Parachuting", "BungeeJumping", "Motorcycling", "Driving",
        "AutoRacing", "Karting", "Atv"
    ] },
    { "name": qsTr("Games"), "kinds": [
        "Billiards", "Bowling", "Darts", "Bocce", "Shuffleboard", "TableFootball", "TugOfWar", "HackySack", "LaserTag",
        "FitnessGaming", "SomatosensoryGame", "VideoGaming", "Esports", "Chess", "Checkers", "Weiqi", "Bridge",
        "BoardGame"
    ] },
    { "name": qsTr("Other"), "kinds": [
        "Multisport", "Triathlon", "ParaSport", "PushWalkSpeed", "IndoorPushWalkSpeed", "PushRunSpeed",
        "IndoorPushRunSpeed", "Exercise", "Activity", "LongJump", "HighJump", "Javelin", "Shot", "Unknown",
        "LightSleep", "DeepSleep", "NotWorn", "PingPong", "Climbing", "REMSleep", "SleepAny", "AwakeSleep", "Navigate",
        "Transition", "HealthSnapshot", "ParallelBar", "HulaHooping", "Lacross", "IndoorRunning", "OutdoorRunning",
        "OutdoorWalking", "OutdoorCycling", "BilliardPool"
    ] }
];
