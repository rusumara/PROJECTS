<!DOCTYPE html>
<html lang="en">

<head>

    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>@yield('title', 'Kratos vs Monster')</title>

    <link rel="preconnect" href="https://fonts.googleapis.com">
    <link href="https://fonts.googleapis.com/css2?family=Cinzel:wght@600;800;900&family=EB+Garamond:ital,wght@0,400;0,600;1,400&display=swap" rel="stylesheet">

    <link rel="stylesheet" href="{{ asset('css/game.css') }}">

</head>

<body>

<div class="bg"></div>
<div class="embers" id="embers"></div>

@yield('content')

<script src="{{ asset('js/battle.js') }}"></script>

</body>

</html>
